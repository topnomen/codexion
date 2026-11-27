/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_sync.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	should_stop(t_simulation *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_mutex);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stop);
}

/* Aucun codeur en attente ne doit bloquer le join final. */
void	broadcast_all(t_simulation *sim)
{
	int	index;

	index = 0;
	while (index < sim->number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[index].mutex);
		pthread_cond_broadcast(&sim->dongles[index].cond);
		pthread_mutex_unlock(&sim->dongles[index].mutex);
		index++;
	}
}

void	request_stop(t_simulation *sim)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
	broadcast_all(sim);
}

int	all_done(t_simulation *sim)
{
	int	index;
	int	count;

	index = 0;
	while (index < sim->number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[index].state_mutex);
		count = sim->coders[index].compile_count;
		pthread_mutex_unlock(&sim->coders[index].state_mutex);
		if (count < sim->number_of_compiles_required)
			return (0);
		index++;
	}
	return (1);
}

/* Le dernier compteur et l'arrêt sont validés sous le même mutex. */
void	complete_compile(t_coder *coder)
{
	t_simulation	*sim;
	int				done;

	sim = coder->sim;
	done = 0;
	pthread_mutex_lock(&sim->stop_mutex);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
	if (!sim->stop && all_done(sim))
	{
		sim->stop = 1;
		done = 1;
	}
	pthread_mutex_unlock(&sim->stop_mutex);
	if (done)
		broadcast_all(sim);
}
