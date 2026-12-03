/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:39 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:58:42 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int initialize_mutexes(t_sim *sim)
{
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&sim->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->state_mutex);
		return (0);
	}
	return (1);
}

static int initialize_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coder_count)
	{
		sim->dongles[i].id = i;
		sim->dongles[i].available = 1;
		sim->dongles[i].available_at = 0;
		sim->dongles[i].heap_size = 0;
		sim->dongles[i].heap_capacity = sim->config.coder_count;
		sim->dongles[i].next_order = 0;
		sim->dongles[i].heap = malloc(sizeof(t_request *)
				* sim->config.coder_count);
		if (sim->dongles[i].heap == NULL)
			return (0);
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		{
			free(sim->dongles[i].heap);
			return (0);
		}
		if (pthread_cond_init(&sim->dongles[i].condition, NULL) != 0)
		{
			pthread_mutex_destroy(&sim->dongles[i].mutex);
			free(sim->dongles[i].heap);
			return (0);
		}
		sim->dongles_initialized++;
		i++;
	}
	return (1);
}

void initialize_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coder_count)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].compile_count = 0;
		sim->coders[i].last_compile_start = sim->start_time;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = \
			&sim->dongles[(i + 1) % sim->config.coder_count];
		i++;
	}
}

int initialize_simulation(t_sim *sim)
{
	sim->stopped = 0;
	sim->coders = NULL;
	sim->dongles = NULL;
	sim->dongles_initialized = 0;
	sim->start_time = get_time_ms();
	if (!initialize_mutexes(sim))
		return (0);
	sim->coders = malloc(sizeof(t_coder) * sim->config.coder_count);
	sim->dongles = malloc(sizeof(t_dongle) * sim->config.coder_count);
	if (sim->coders == NULL || sim->dongles == NULL)
	{
		free(sim->coders);
		free(sim->dongles);
		pthread_mutex_destroy(&sim->print_mutex);
		pthread_mutex_destroy(&sim->state_mutex);
		return (0);
	}
	if (!initialize_dongles(sim))
	{
		destroy_simulation(sim);
		return (0);
	}
	initialize_coders(sim);
	return (1);
}

void destroy_simulation(t_sim *sim)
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
