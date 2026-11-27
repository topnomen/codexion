/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* L'horloge epoch en millisecondes sert aussi aux attentes absolues. */
long	now_ms(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) != 0)
		return (0);
	return (time.tv_sec * 1000L + time.tv_usec / 1000L);
}

/* Chaque mutex déjà créé est détruit si le suivant échoue. */
static int	init_mutexes(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mutex);
		return (0);
	}
	if (pthread_mutex_init(&sim->arrival_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->log_mutex);
		pthread_mutex_destroy(&sim->stop_mutex);
		return (0);
	}
	return (1);
}

static void	set_start(t_simulation *sim)
{
	int	index;

	sim->start_time = now_ms();
	index = 0;
	while (index < sim->number_of_coders)
	{
		sim->coders[index].last_compile_start = sim->start_time;
		index++;
	}
	if (sim->number_of_compiles_required == 0)
		sim->stop = 1;
}

int	init_simulation(t_simulation *sim)
{
	sim->coders = NULL;
	sim->dongles = NULL;
	sim->stop = 0;
	sim->arrival_counter = 0;
	if (!init_mutexes(sim))
		return (0);
	if (!init_arrays(sim))
	{
		pthread_mutex_destroy(&sim->arrival_mutex);
		pthread_mutex_destroy(&sim->log_mutex);
		pthread_mutex_destroy(&sim->stop_mutex);
		return (0);
	}
	set_start(sim);
	return (1);
}

void	destroy_simulation(t_simulation *sim)
{
	int	index;

	index = 0;
	while (index < sim->number_of_coders)
	{
		pthread_mutex_destroy(&sim->coders[index].state_mutex);
		index++;
	}
	destroy_dongles(sim, sim->number_of_coders);
	free_arrays(sim);
	pthread_mutex_destroy(&sim->arrival_mutex);
	pthread_mutex_destroy(&sim->log_mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
}
