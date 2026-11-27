/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Les tranches limitent à la fois la latence d'arrêt et usleep. */
static void	sleep_phase(t_simulation *sim, long duration)
{
	long	end;
	long	remaining;
	long	chunk;

	end = now_ms() + duration;
	while (!should_stop(sim))
	{
		remaining = end - now_ms();
		if (remaining <= 0)
			return ;
		chunk = remaining;
		if (chunk > 10)
			chunk = 10;
		usleep((unsigned int)chunk * 1000U);
	}
}

static int	compile_phase(t_coder *coder)
{
	if (should_stop(coder->sim) || !begin_compile(coder))
	{
		release_pair(coder);
		usleep(1000);
		return (0);
	}
	log_state(coder, "is compiling");
	sleep_phase(coder->sim, coder->sim->time_to_compile);
	release_pair(coder);
	complete_compile(coder);
	return (1);
}

static void	coder_cycle(t_coder *coder)
{
	if (!acquire_pair(coder))
		return ;
	if (!compile_phase(coder))
		return ;
	if (should_stop(coder->sim))
		return ;
	log_state(coder, "is debugging");
	sleep_phase(coder->sim, coder->sim->time_to_debug);
	if (should_stop(coder->sim))
		return ;
	log_state(coder, "is refactoring");
	sleep_phase(coder->sim, coder->sim->time_to_refactor);
}

void	*coder_routine(void *argument)
{
	t_coder	*coder;

	coder = (t_coder *)argument;
	while (!should_stop(coder->sim))
		coder_cycle(coder);
	return (NULL);
}
