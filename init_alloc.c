/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_alloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_arrays(t_simulation *sim)
{
	free(sim->coders);
	free(sim->dongles);
	sim->coders = NULL;
	sim->dongles = NULL;
}

/* La mise à zéro rend tous les états initiaux explicites. */
static int	allocate_arrays(t_simulation *sim)
{
	sim->coders = malloc(sizeof(t_coder) * sim->number_of_coders);
	if (sim->coders == NULL)
		return (0);
	sim->dongles = malloc(sizeof(t_dongle) * sim->number_of_coders);
	if (sim->dongles == NULL)
	{
		free(sim->coders);
		sim->coders = NULL;
		return (0);
	}
	memset(sim->coders, 0,
		sizeof(t_coder) * sim->number_of_coders);
	memset(sim->dongles, 0,
		sizeof(t_dongle) * sim->number_of_coders);
	return (1);
}

int	init_arrays(t_simulation *sim)
{
	if (!allocate_arrays(sim))
		return (0);
	if (!init_dongles(sim))
	{
		free_arrays(sim);
		return (0);
	}
	if (!init_coders(sim))
	{
		destroy_dongles(sim, sim->number_of_coders);
		free_arrays(sim);
		return (0);
	}
	return (1);
}
