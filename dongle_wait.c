/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_wait.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* L'échéance reste figée tant que le codeur ne peut pas compiler. */
static void	prepare_waiter(t_coder *coder, t_waiter *waiter)
{
	t_simulation	*sim;

	sim = coder->sim;
	waiter->coder_id = coder->id;
	pthread_mutex_lock(&sim->arrival_mutex);
	waiter->arrival_order = sim->arrival_counter;
	sim->arrival_counter++;
	pthread_mutex_unlock(&sim->arrival_mutex);
	pthread_mutex_lock(&coder->state_mutex);
	waiter->deadline = coder->last_compile_start + sim->time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	if (sim->scheduler == SCHED_EDF)
		waiter->priority = waiter->deadline;
	else
		waiter->priority = waiter->arrival_order;
}

/* Seule la racine du tas peut acquérir le dongle. */
static int	try_take(t_coder *coder, t_dongle *dongle)
{
	t_waiter	*first;
	long		now;

	now = now_ms();
	first = heap_peek(dongle->waiters);
	if (!dongle->available || now < dongle->cooldown_until)
		return (0);
	if (first == NULL || first->coder_id != coder->id)
		return (0);
	heap_extract_min(dongle->waiters, NULL);
	dongle->available = 0;
	return (1);
}

/* L'attente absolue se termine avec le cooldown, même sans signal. */
static int	wait_turn(t_dongle *dongle)
{
	struct timespec	deadline;
	long			now;
	int				status;

	now = now_ms();
	if (dongle->available && now < dongle->cooldown_until)
	{
		deadline.tv_sec = dongle->cooldown_until / 1000L;
		deadline.tv_nsec = (dongle->cooldown_until % 1000L) * 1000000L;
		status = pthread_cond_timedwait(&dongle->cond, &dongle->mutex,
				&deadline);
		if (status == ETIMEDOUT)
			return (0);
		return (status);
	}
	return (pthread_cond_wait(&dongle->cond, &dongle->mutex));
}

static int	abort_wait(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_unlock(&dongle->mutex);
	request_stop(coder->sim);
	return (0);
}

/* Le même mutex protège l'état du dongle et toutes les opérations du tas. */
int	wait_for_dongle(t_coder *coder, t_dongle *dongle)
{
	t_waiter	waiter;

	pthread_mutex_lock(&dongle->mutex);
	prepare_waiter(coder, &waiter);
	if (!heap_insert(dongle->waiters, waiter))
		return (abort_wait(coder, dongle));
	while (!should_stop(coder->sim))
	{
		if (try_take(coder, dongle))
		{
			pthread_mutex_unlock(&dongle->mutex);
			return (1);
		}
		if (wait_turn(dongle) != 0)
			return (abort_wait(coder, dongle));
	}
	pthread_mutex_unlock(&dongle->mutex);
	return (0);
}
