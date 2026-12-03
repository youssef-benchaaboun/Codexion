/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:13 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:58:14 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int cooldown_finished(t_dongle *dongle)
{
	if (dongle->available_at == 0)
		return (0);
	if (get_time_ms() < dongle->available_at)
		return (0);
	dongle->available = 1;
	dongle->available_at = 0;
	return (1);
}

int take_dongle(t_coder *coder, t_dongle *dongle)
{
	long long		remaining;
	struct timespec	deadline;
	t_request		request;

	request.coder = coder;
	pthread_mutex_lock(&coder->sim->state_mutex);
	request.deadline = coder->last_compile_start
		+ coder->sim->config.time_to_burnout;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	pthread_mutex_lock(&dongle->mutex);
	request.order = dongle->next_order++;
	if (!queue_push(dongle, &request, coder->sim->config.scheduler))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	pthread_cond_broadcast(&dongle->condition);
	while (!simulation_stopped(coder->sim))
	{
		cooldown_finished(dongle);
		if (dongle->available && queue_peek(dongle) == &request)
		{
			queue_pop(dongle, coder->sim->config.scheduler);
			dongle->available = 0;
			dongle->available_at = 0;
			pthread_mutex_unlock(&dongle->mutex);
			log_message(coder, "has taken a dongle");
			return (1);
		}
		if (dongle->available_at > 0)
		{
			remaining = dongle->available_at - get_time_ms();
			if (remaining < 0)
				remaining = 0;
			deadline = realtime_deadline_after(remaining);
			pthread_cond_timedwait(&dongle->condition, &dongle->mutex,
				&deadline);
		}
		else
			pthread_cond_wait(&dongle->condition, &dongle->mutex);
	}
	queue_remove(dongle, &request, coder->sim->config.scheduler);
	pthread_mutex_unlock(&dongle->mutex);
	return (0);
}

void release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->available = 0;
	dongle->available_at = get_time_ms() \
		+ coder->sim->config.dongle_cooldown;
	pthread_cond_broadcast(&dongle->condition);
	pthread_mutex_unlock(&dongle->mutex);
}

int take_two_dongles(t_coder *coder)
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
	if (coder->id == coder->sim->config.coder_count)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	else
	{
		first = coder->left_dongle;
		second = coder->right_dongle;
	}
	if (!take_dongle(coder, first))
		return (0);
	if (!take_dongle(coder, second))
	{
		release_dongle(coder, first);
		return (0);
	}
	return (1);
}

void release_two_dongles(t_coder *coder)
{
	release_dongle(coder, coder->left_dongle);
	if (coder->right_dongle != coder->left_dongle)
		release_dongle(coder, coder->right_dongle);
}
