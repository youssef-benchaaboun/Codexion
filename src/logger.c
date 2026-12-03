/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:58:49 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:58:50 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	log_message(t_coder *coder, char *message)
{
	long long	timestamp;

	pthread_mutex_lock(&coder->sim->print_mutex);
	if (!simulation_stopped(coder->sim))
	{
		timestamp = get_time_ms() - coder->sim->start_time;
		printf("%lld %d %s\n", timestamp, coder->id, message);
	}
	pthread_mutex_unlock(&coder->sim->print_mutex);
}

void	log_burnout(t_coder *coder)
{
	long long	timestamp;

	pthread_mutex_lock(&coder->sim->print_mutex);
	timestamp = get_time_ms() - coder->sim->start_time;
	printf("%lld %d burned out\n", timestamp, coder->id);
	pthread_mutex_unlock(&coder->sim->print_mutex);
}
