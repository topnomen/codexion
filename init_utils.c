/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles(t_simulation *sim, int count)
{
	int	index;

	index = 0;
	while (index < count)
	{
		heap_destroy(sim->dongles[index].waiters);
		pthread_cond_destroy(&sim->dongles[index].cond);
		pthread_mutex_destroy(&sim->dongles[index].mutex);
		index++;
	}
}

static int	init_one_dongle(t_simulation *sim, int index)
{
	t_dongle	*dongle;

	dongle = &sim->dongles[index];
	dongle->id = index;
	dongle->available = 1;
	dongle->cooldown_until = 0;
	dongle->sim = sim;
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (0);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mutex);
		return (0);
	}
	dongle->waiters = heap_create(2);
	if (dongle->waiters == NULL)
	{
		pthread_cond_destroy(&dongle->cond);
		pthread_mutex_destroy(&dongle->mutex);
		return (0);
	}
	return (1);
}

int	init_dongles(t_simulation *sim)
{
	int	index;

	index = 0;
	while (index < sim->number_of_coders)
	{
		if (!init_one_dongle(sim, index))
		{
			destroy_dongles(sim, index);
			return (0);
		}
		index++;
	}
	return (1);
}

/* Le partage circulaire donne un seul dongle au codeur solitaire. */
static int	init_one_coder(t_simulation *sim, int index)
{
	t_coder	*coder;

	coder = &sim->coders[index];
	coder->id = index + 1;
	coder->last_compile_start = 0;
	coder->compile_count = 0;
	coder->left = &sim->dongles[index];
	coder->right = &sim->dongles[(index + 1)
		% sim->number_of_coders];
	coder->sim = sim;
	if (pthread_mutex_init(&coder->state_mutex, NULL) != 0)
		return (0);
	return (1);
}

int	init_coders(t_simulation *sim)
{
	int	index;

	index = 0;
	while (index < sim->number_of_coders)
	{
		if (!init_one_coder(sim, index))
		{
			while (index > 0)
			{
				index--;
				pthread_mutex_destroy(&sim->coders[index].state_mutex);
			}
			return (0);
		}
		index++;
	}
	return (1);
}
