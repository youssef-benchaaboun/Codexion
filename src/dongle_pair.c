/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_pair.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:00:00 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 18:00:00 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->available = 0;
	dongle->available_at = get_time_ms()
		+ coder->sim->config.dongle_cooldown;
	pthread_cond_broadcast(&dongle->condition);
	pthread_mutex_unlock(&dongle->mutex);
}

static void	order_dongles(t_coder *coder, t_dongle **first,
		t_dongle **second)
{
	if (coder->id == coder->sim->config.coder_count)
	{
		*first = coder->right_dongle;
		*second = coder->left_dongle;
	}
	else
	{
		*first = coder->left_dongle;
		*second = coder->right_dongle;
	}
}

int	take_two_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	if (coder->left_dongle == coder->right_dongle)
	{
		if (!take_dongle(coder, coder->left_dongle))
			return (0);
		while (!simulation_stopped(coder->sim))
			usleep(500);
		release_dongle(coder, coder->left_dongle);
		return (0);
	}
	order_dongles(coder, &first, &second);
	if (!take_dongle(coder, first))
		return (0);
	if (!take_dongle(coder, second))
	{
		release_dongle(coder, first);
		return (0);
	}
	return (1);
}

void	release_two_dongles(t_coder *coder)
{
	release_dongle(coder, coder->left_dongle);
	if (coder->right_dongle != coder->left_dongle)
		release_dongle(coder, coder->right_dongle);
}
