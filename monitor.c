/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Le contrôle périodique limite le dépassement théorique à une milliseconde. */
static int	check_coder(t_coder *coder)
{
	long	deadline;
	long	now;

	pthread_mutex_lock(&coder->state_mutex);
	deadline = coder->last_compile_start + coder->sim->time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	now = now_ms();
	if (now >= deadline)
		return (log_burnout(coder));
	return (0);
}

void	*monitor_routine(void *argument)
{
	t_simulation	*sim;
	int				index;

	sim = (t_simulation *)argument;
	while (!should_stop(sim))
	{
		index = 0;
		while (index < sim->number_of_coders)
		{
			if (check_coder(&sim->coders[index]))
				return (NULL);
			index++;
		}
		usleep(1000);
	}
	return (NULL);
}
