	/* ************************************************************************** */
	/*                                                                            */
	/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
	/*                                                    +:+ +:+         +:+     */
	/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
	/*                                                +#+#+#+#+#+   +#+           */
	/*   Created: 2026/12/03 16:57:29 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:57:32 by yoben-ch         ###   ########.fr       */
	/*                                                                            */
	/* ************************************************************************** */

#include "../include/codexion.h"

int get_compile_count(t_coder *coder)
{
	int	count;

	pthread_mutex_lock(&coder->sim->state_mutex);
	count = coder->compile_count;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	return (count);
}

void set_compile_start(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->sim->state_mutex);
}

void increment_compile_count(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->sim->state_mutex);
}

void *coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!simulation_stopped(coder->sim)
		&& get_compile_count(coder) < coder->sim->config.required_compiles)
	{
		if (!take_two_dongles(coder))
			break ;
		if (simulation_stopped(coder->sim))
		{
			release_two_dongles(coder);
			break ;
		}
		set_compile_start(coder);
		log_message(coder, "is compiling");
		sleep_ms(coder->sim, coder->sim->config.time_to_compile);
		increment_compile_count(coder);
		release_two_dongles(coder);
		if (simulation_stopped(coder->sim))
			break ;
		log_message(coder, "is debugging");
		sleep_ms(coder->sim, coder->sim->config.time_to_debug);
		if (simulation_stopped(coder->sim))
			break ;
		log_message(coder, "is refactoring");
		sleep_ms(coder->sim, coder->sim->config.time_to_refactor);
	}
	return (NULL);
}

int create_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coder_count)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (i);
		i++;
	}
	return (i);
}

void join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}
