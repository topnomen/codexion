/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Deux places initiales évitent une allocation quadratique. */
t_heap	*heap_create(int capacity)
{
	t_heap	*heap;

	if (capacity < 1)
		return (NULL);
	heap = malloc(sizeof(t_heap));
	if (heap == NULL)
		return (NULL);
	heap->items = malloc(sizeof(t_waiter) * capacity);
	if (heap->items == NULL)
	{
		free(heap);
		return (NULL);
	}
	heap->size = 0;
	heap->capacity = capacity;
	return (heap);
}

void	heap_destroy(t_heap *heap)
{
	if (heap == NULL)
		return ;
	free(heap->items);
	free(heap);
}

/* La priorité est l'arrivée en FIFO et l'échéance en EDF. */
int	waiter_less(t_waiter left, t_waiter right)
{
	if (left.priority != right.priority)
		return (left.priority < right.priority);
	return (left.coder_id < right.coder_id);
}

void	sift_up(t_heap *heap, int index)
{
	t_waiter	temporary;
	int			parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!waiter_less(heap->items[index], heap->items[parent]))
			break ;
		temporary = heap->items[index];
		heap->items[index] = heap->items[parent];
		heap->items[parent] = temporary;
		index = parent;
	}
}

void	sift_down(t_heap *heap, int index)
{
	t_waiter	temporary;
	int			child;

	child = index * 2 + 1;
	while (child < heap->size)
	{
		if (child + 1 < heap->size
			&& waiter_less(heap->items[child + 1], heap->items[child]))
			child++;
		if (!waiter_less(heap->items[child], heap->items[index]))
			break ;
		temporary = heap->items[index];
		heap->items[index] = heap->items[child];
		heap->items[child] = temporary;
		index = child;
		child = index * 2 + 1;
	}
}
