/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	take_dongle(t_coder *coder, t_dongle *dongle)
{
	if (!wait_for_dongle(coder, dongle))
		return (0);
	log_state(coder, "has taken a dongle");
	return (1);
}

/* La diffusion fait réévaluer les priorités par tous les prétendants. */
void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	int	status;

	pthread_mutex_lock(&dongle->mutex);
	dongle->available = 1;
	dongle->cooldown_until = now_ms() + coder->sim->dongle_cooldown;
	status = pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
	if (status != 0)
		request_stop(coder->sim);
}
