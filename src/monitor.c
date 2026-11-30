#include "../include/codexion.h"

static int coder_burned_out(t_sim *sim, int index)
{
	long long	last_compile;
	int			compile_count;

	pthread_mutex_lock(&sim->state_mutex);
	last_compile = sim->coders[index].last_compile_start;
	compile_count = sim->coders[index].compile_count;
	pthread_mutex_unlock(&sim->state_mutex);
	if (compile_count >= sim->config.required_compiles)
		return (0);
	if (get_time_ms() - last_compile >= sim->config.time_to_burnout)
		return (1);
	return (0);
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
			if (coder_burned_out(sim, i))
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