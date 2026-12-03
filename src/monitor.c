/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:04 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:58:06 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int stop_if_burned_out(t_sim *sim, int index)
{
	long long	now;
	int			burned_out;

	now = get_time_ms();
	burned_out = 0;
	pthread_mutex_lock(&sim->state_mutex);
	if (sim->coders[index].compile_count < sim->config.required_compiles
		&& now - sim->coders[index].last_compile_start
		>= sim->config.time_to_burnout)
	{
		sim->stopped = 1;
		burned_out = 1;
	}
	pthread_mutex_unlock(&sim->state_mutex);
	return (burned_out);
}

void *monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;

	sim = (t_sim *)arg;
	while (!simulation_stopped(sim))
	{
		if (all_coders_finished(sim))
		{
			stop_simulation(sim);
			break ;
		}
		i = 0;
		while (i < sim->config.coder_count)
		{
			if (stop_if_burned_out(sim, i))
			{
				log_burnout(&sim->coders[i]);
				stop_simulation(sim);
				return (NULL);
			}
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
