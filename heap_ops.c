/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Le tableau est copié manuellement car realloc est interdit. */
static int	heap_grow(t_heap *heap)
{
	t_waiter	*items;
	int			index;

	items = malloc(sizeof(t_waiter) * heap->capacity * 2);
	if (items == NULL)
		return (0);
	index = 0;
	while (index < heap->size)
	{
		items[index] = heap->items[index];
		index++;
	}
	free(heap->items);
	heap->items = items;
	heap->capacity *= 2;
	return (1);
}

int	heap_insert(t_heap *heap, t_waiter waiter)
{
	if (heap->size == heap->capacity && !heap_grow(heap))
		return (0);
	heap->items[heap->size] = waiter;
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (1);
}

int	heap_extract_min(t_heap *heap, t_waiter *waiter)
{
	if (heap->size == 0)
		return (0);
	if (waiter != NULL)
		*waiter = heap->items[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->items[0] = heap->items[heap->size];
		sift_down(heap, 0);
	}
	return (1);
}

t_waiter	*heap_peek(t_heap *heap)
{
	if (heap->size == 0)
		return (NULL);
	return (&heap->items[0]);
}
