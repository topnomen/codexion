/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* La conversion locale évite les fonctions de formatage non autorisées. */
static int	append_number(char *buffer, int index, long value)
{
	char	digits[32];
	int		count;

	count = 0;
	if (value == 0)
		buffer[index++] = '0';
	while (value > 0)
	{
		digits[count] = (char)('0' + value % 10);
		value /= 10;
		count++;
	}
	while (count > 0)
	{
		count--;
		buffer[index++] = digits[count];
	}
	return (index);
}

static int	append_text(char *buffer, int index, const char *text)
{
	while (*text != '\0')
	{
		buffer[index] = *text;
		index++;
		text++;
	}
	return (index);
}

int	build_log(t_coder *coder, const char *message, long timestamp,
		char *buffer)
{
	int	index;

	index = append_number(buffer, 0, timestamp);
	index = append_text(buffer, index, " ");
	index = append_number(buffer, index, coder->id);
	index = append_text(buffer, index, " ");
	index = append_text(buffer, index, message);
	buffer[index++] = '\n';
	buffer[index] = '\0';
	return (index);
}

void	write_line(const char *buffer, int length)
{
	ssize_t	written;
	int		offset;

	offset = 0;
	while (offset < length)
	{
		written = write(1, buffer + offset, length - offset);
		if (written <= 0)
			return ;
		offset += written;
	}
}

/* write affiche immédiatement sans employer fflush, qui est interdit. */
void	log_state(t_coder *coder, const char *message)
{
	char	buffer[128];
	int		length;
	long	timestamp;

	timestamp = now_ms() - coder->sim->start_time;
	length = build_log(coder, message, timestamp, buffer);
	pthread_mutex_lock(&coder->sim->stop_mutex);
	if (!coder->sim->stop)
	{
		pthread_mutex_lock(&coder->sim->log_mutex);
		write_line(buffer, length);
		pthread_mutex_unlock(&coder->sim->log_mutex);
	}
	pthread_mutex_unlock(&coder->sim->stop_mutex);
}
