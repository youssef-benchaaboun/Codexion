/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   priority_queue.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:59:17 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:59:18 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int comes_first(t_request *a, t_request *b, t_scheduler scheduler)
{
	if (scheduler == POLICY_EDF && a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	if (a->order != b->order)
		return (a->order < b->order);
	return (a->coder->id < b->coder->id);
}

static void swap_requests(t_request **a, t_request **b)
{
	t_request	*temporary;

	temporary = *a;
	*a = *b;
	*b = temporary;
}

static void sift_up(t_dongle *dongle, int index, t_scheduler scheduler)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!comes_first(dongle->heap[index], dongle->heap[parent], scheduler))
			break ;
		swap_requests(&dongle->heap[index], &dongle->heap[parent]);
		index = parent;
	}
}

static void sift_down(t_dongle *dongle, int index, t_scheduler scheduler)
{
	int	left;
	int	right;
	int	best;

	while (1)
	{
		left = index * 2 + 1;
		right = left + 1;
		best = index;
		if (left < dongle->heap_size && comes_first(dongle->heap[left],
				dongle->heap[best], scheduler))
			best = left;
		if (right < dongle->heap_size && comes_first(dongle->heap[right],
				dongle->heap[best], scheduler))
			best = right;
		if (best == index)
			break ;
		swap_requests(&dongle->heap[index], &dongle->heap[best]);
		index = best;
	}
}

int queue_push(t_dongle *dongle, t_request *request, t_scheduler scheduler)
{
	if (dongle->heap_size >= dongle->heap_capacity)
		return (0);
	dongle->heap[dongle->heap_size] = request;
	sift_up(dongle, dongle->heap_size, scheduler);
	dongle->heap_size++;
	return (1);
}

t_request *queue_peek(t_dongle *dongle)
{
	if (dongle->heap_size == 0)
		return (NULL);
	return (dongle->heap[0]);
}

t_request *queue_pop(t_dongle *dongle, t_scheduler scheduler)
{
	t_request	*request;

	if (dongle->heap_size == 0)
		return (NULL);
	request = dongle->heap[0];
	dongle->heap_size--;
	if (dongle->heap_size > 0)
	{
		dongle->heap[0] = dongle->heap[dongle->heap_size];
		sift_down(dongle, 0, scheduler);
	}
	return (request);
}

void queue_remove(t_dongle *dongle, t_request *request, t_scheduler scheduler)
{
	int	i;

	i = 0;
	while (i < dongle->heap_size && dongle->heap[i] != request)
		i++;
	if (i == dongle->heap_size)
		return ;
	dongle->heap_size--;
	if (i == dongle->heap_size)
		return ;
	dongle->heap[i] = dongle->heap[dongle->heap_size];
	sift_up(dongle, i, scheduler);
	sift_down(dongle, i, scheduler);
}
