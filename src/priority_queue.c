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

int	queue_push(t_dongle *dongle, t_request *request, t_scheduler scheduler)
{
	if (dongle->heap_size >= dongle->heap_capacity)
		return (0);
	dongle->heap[dongle->heap_size] = request;
	heap_sift_up(dongle, dongle->heap_size, scheduler);
	dongle->heap_size++;
	return (1);
}

t_request	*queue_peek(t_dongle *dongle)
{
	if (dongle->heap_size == 0)
		return (NULL);
	return (dongle->heap[0]);
}

t_request	*queue_pop(t_dongle *dongle, t_scheduler scheduler)
{
	t_request	*request;

	if (dongle->heap_size == 0)
		return (NULL);
	request = dongle->heap[0];
	dongle->heap_size--;
	if (dongle->heap_size > 0)
	{
		dongle->heap[0] = dongle->heap[dongle->heap_size];
		heap_sift_down(dongle, 0, scheduler);
	}
	return (request);
}

void	queue_remove(t_dongle *dongle, t_request *request,
		t_scheduler scheduler)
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
	heap_sift_up(dongle, i, scheduler);
	heap_sift_down(dongle, i, scheduler);
}
