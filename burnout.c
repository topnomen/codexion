/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   burnout.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* La seconde vérification sous state_mutex écarte les alertes obsolètes. */
int	log_burnout(t_coder *coder)
{
	t_simulation	*sim;
	char			buffer[128];
	long			now;
	int				logged;

	sim = coder->sim;
	logged = 0;
	pthread_mutex_lock(&sim->stop_mutex);
	pthread_mutex_lock(&coder->state_mutex);
	now = now_ms();
	if (!sim->stop
		&& now >= coder->last_compile_start + sim->time_to_burnout)
	{
		pthread_mutex_lock(&sim->log_mutex);
		sim->stop = 1;
		write_line(buffer, build_log(coder, "burned out",
				now - sim->start_time, buffer));
		pthread_mutex_unlock(&sim->log_mutex);
		logged = 1;
	}
	pthread_mutex_unlock(&coder->state_mutex);
	pthread_mutex_unlock(&sim->stop_mutex);
	if (logged)
		broadcast_all(sim);
	return (logged);
}
