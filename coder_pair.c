/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_pair.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* L'ordre global des indices supprime toute attente circulaire. */
int	acquire_pair(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (first->id > second->id)
	{
		first = coder->right;
		second = coder->left;
	}
	if (!take_dongle(coder, first))
		return (0);
	if (first == second)
		return (1);
	if (!take_dongle(coder, second))
	{
		release_dongle(coder, first);
		return (0);
	}
	return (1);
}

void	release_pair(t_coder *coder)
{
	if (coder->left == coder->right)
	{
		release_dongle(coder, coder->left);
		return ;
	}
	if (coder->left->id < coder->right->id)
	{
		release_dongle(coder, coder->right);
		release_dongle(coder, coder->left);
		return ;
	}
	release_dongle(coder, coder->left);
	release_dongle(coder, coder->right);
}

/* Un départ trop tardif ne doit jamais masquer l'ancienne échéance. */
int	begin_compile(t_coder *coder)
{
	long	now;
	int		valid;

	valid = 1;
	pthread_mutex_lock(&coder->state_mutex);
	now = now_ms();
	if (now >= coder->last_compile_start + coder->sim->time_to_burnout)
		valid = 0;
	else
		coder->last_compile_start = now;
	pthread_mutex_unlock(&coder->state_mutex);
	return (valid);
}
