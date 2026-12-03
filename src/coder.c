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

static int	compile(t_coder *coder)
{
	if (!take_two_dongles(coder))
		return (0);
	if (simulation_stopped(coder->sim))
	{
		release_two_dongles(coder);
		return (0);
	}
	set_compile_start(coder);
	log_message(coder, "is compiling");
	sleep_ms(coder->sim, coder->sim->config.time_to_compile);
	increment_compile_count(coder);
	release_two_dongles(coder);
	return (!simulation_stopped(coder->sim));
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!simulation_stopped(coder->sim)
		&& get_compile_count(coder) < coder->sim->config.required_compiles)
	{
		if (!compile(coder))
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

int	create_coders(t_sim *sim)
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

void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}
