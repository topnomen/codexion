/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Le parcours manuel garantit qu'aucun chiffre ou dépassement n'est accepté. */
static int	valid_integer(const char *text)
{
	long	value;
	int		digit;

	value = 0;
	while (*text != '\0')
	{
		if (*text < '0' || *text > '9')
			return (0);
		digit = *text - '0';
		if (value > (INT_MAX - digit) / 10)
			return (0);
		value = value * 10 + digit;
		text++;
	}
	return (1);
}

/* La conversion n'intervient qu'après validation pour sécuriser atoi. */
int	parse_long(const char *text, long *value)
{
	if (text == NULL || value == NULL || *text == '\0')
		return (0);
	if (!valid_integer(text))
		return (0);
	*value = atoi(text);
	return (1);
}

/* Les huit paramètres sont obligatoires et leurs positions sont fixes. */
static int	read_values(char **argv, t_simulation *sim)
{
	long	coders;
	long	required;

	if (!parse_long(argv[1], &coders) || coders < 1)
		return (0);
	if (!parse_long(argv[2], &sim->time_to_burnout))
		return (0);
	if (!parse_long(argv[3], &sim->time_to_compile))
		return (0);
	if (!parse_long(argv[4], &sim->time_to_debug))
		return (0);
	if (!parse_long(argv[5], &sim->time_to_refactor))
		return (0);
	if (!parse_long(argv[6], &required))
		return (0);
	if (!parse_long(argv[7], &sim->dongle_cooldown))
		return (0);
	sim->number_of_coders = (int)coders;
	sim->number_of_compiles_required = (int)required;
	return (1);
}

/* Seules les deux orthographes du sujet sont acceptées. */
int	parse_args(int argc, char **argv, t_simulation *sim)
{
	if (argc != 9 || !read_values(argv, sim))
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		sim->scheduler = SCHED_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		sim->scheduler = SCHED_EDF;
	else
		return (0);
	return (1);
}
