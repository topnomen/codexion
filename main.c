/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Le moniteur surveille aussi la toute première échéance. */
static int	create_threads(t_simulation *sim, pthread_t *monitor,
		int *monitor_created, int *coder_count)
{
	if (pthread_create(monitor, NULL, monitor_routine, sim) != 0)
		return (0);
	*monitor_created = 1;
	while (*coder_count < sim->number_of_coders)
	{
		if (pthread_create(&sim->coders[*coder_count].thread, NULL,
				coder_routine, &sim->coders[*coder_count]) != 0)
		{
			request_stop(sim);
			return (0);
		}
		(*coder_count)++;
	}
	return (1);
}

static int	join_coders(t_simulation *sim, int coder_count)
{
	int	index;
	int	status;

	index = 0;
	status = 1;
	while (index < coder_count)
	{
		if (pthread_join(sim->coders[index].thread, NULL) != 0)
			status = 0;
		index++;
	}
	return (status);
}

int	main(int argc, char **argv)
{
	t_simulation	sim;
	pthread_t		monitor;
	int				monitor_created;
	int				coder_count;
	int				status;

	memset(&sim, 0, sizeof(sim));
	if (!parse_args(argc, argv, &sim) || !init_simulation(&sim))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	monitor_created = 0;
	coder_count = 0;
	status = 0;
	if (!sim.stop && !create_threads(&sim, &monitor, &monitor_created,
			&coder_count))
		status = 1;
	if (!join_coders(&sim, coder_count))
		status = 1;
	if (monitor_created && pthread_join(monitor, NULL) != 0)
		status = 1;
	destroy_simulation(&sim);
	return (status);
}
