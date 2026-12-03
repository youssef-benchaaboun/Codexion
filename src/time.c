/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:27 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:58:29 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

long long get_time_ms(void)
{
	struct timespec	time;

	if (clock_gettime(CLOCK_MONOTONIC, &time) != 0)
		return (-1);
	return (time.tv_sec * 1000LL + time.tv_nsec / 1000000LL);
}

struct timespec realtime_deadline_after(long long duration_ms)
{
	struct timespec	time;
	long long		nanoseconds;

	clock_gettime(CLOCK_REALTIME, &time);
	time.tv_sec += duration_ms / 1000;
	nanoseconds = time.tv_nsec + (duration_ms % 1000) * 1000000LL;
	time.tv_sec += nanoseconds / 1000000000LL;
	time.tv_nsec = nanoseconds % 1000000000LL;
	return (time);
}

void sleep_ms(t_sim *sim, long long duration_ms)
{
	long long	end;

	end = get_time_ms() + duration_ms;
	while (!simulation_stopped(sim) && get_time_ms() < end)
		usleep(1000);
}
