/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:00:00 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 18:00:00 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	comes_first(t_request *a, t_request *b, t_scheduler scheduler)
{
	if (scheduler == POLICY_EDF && a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	if (a->order != b->order)
		return (a->order < b->order);
	return (a->coder->id < b->coder->id);
}

static void	swap_requests(t_request **a, t_request **b)
{
	t_request	*temporary;

	temporary = *a;
	*a = *b;
	*b = temporary;
}

void	heap_sift_up(t_dongle *dongle, int index, t_scheduler scheduler)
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

void	heap_sift_down(t_dongle *dongle, int index, t_scheduler scheduler)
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
