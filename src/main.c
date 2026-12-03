/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:57:52 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:57:53 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int main(int argc, char **argv)
{
	t_sim	sim;
	int		created;

	if (!parse_arguments(argc, argv, &sim.config))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (!initialize_simulation(&sim))
		return (1);
	created = create_coders(&sim);
	if (created != sim.config.coder_count)
	{
		stop_simulation(&sim);
		join_coders(&sim, created);
		destroy_simulation(&sim);
		return (1);
	}
	if (pthread_create(&sim.monitor_thread, NULL,
			monitor_routine, &sim) != 0)
	{
		stop_simulation(&sim);
		join_coders(&sim, created);
		destroy_simulation(&sim);
		return (1);
	}
	join_coders(&sim, created);
	pthread_join(sim.monitor_thread, NULL);
	destroy_simulation(&sim);
	return (0);
}
