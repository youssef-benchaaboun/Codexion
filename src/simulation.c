/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:59:28 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:59:29 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	simulation_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->state_mutex);
	stopped = sim->stopped;
	pthread_mutex_unlock(&sim->state_mutex);
	return (stopped);
}

void	stop_simulation(t_sim *sim)
{
	int	i;

	pthread_mutex_lock(&sim->state_mutex);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	i = 0;
	while (i < sim->config.coder_count)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].condition);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

int	all_coders_finished(t_sim *sim)
{
	int	i;
	int	finished;

	finished = 1;
	pthread_mutex_lock(&sim->state_mutex);
	i = 0;
	while (i < sim->config.coder_count)
	{
		if (sim->coders[i].compile_count < sim->config.required_compiles)
		{
			finished = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&sim->state_mutex);
	return (finished);
}

void	destroy_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->dongles_initialized)
	{
		pthread_cond_destroy(&sim->dongles[i].condition);
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		free(sim->dongles[i].heap);
		i++;
	}
	free(sim->coders);
	free(sim->dongles);
	pthread_mutex_destroy(&sim->print_mutex);
	pthread_mutex_destroy(&sim->state_mutex);
}
