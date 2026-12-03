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

static int	run_simulation(t_sim *sim)
{
	int		created;

	created = create_coders(sim);
	if (created != sim->config.coder_count)
	{
		stop_simulation(sim);
		join_coders(sim, created);
		return (1);
	}
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
	{
		stop_simulation(sim);
		join_coders(sim, created);
		return (1);
	}
	join_coders(sim, created);
	pthread_join(sim->monitor_thread, NULL);
	return (0);
}

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		status;

	if (!parse_arguments(argc, argv, &sim.config))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (!initialize_simulation(&sim))
		return (1);
	status = run_simulation(&sim);
	destroy_simulation(&sim);
	return (status);
}
