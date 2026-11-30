#include "../include/codexion.h"

static void set_test_config(t_sim *sim)
{
	sim->config.coder_count = 3;
	sim->config.time_to_burnout = 1000;
	sim->config.time_to_compile = 200;
	sim->config.time_to_debug = 100;
	sim->config.time_to_refactor = 100;
	sim->config.required_compiles = 3;
	sim->config.dongle_cooldown = 50;
}

int main(void)
{
	t_sim	sim;
	int		created;

	set_test_config(&sim);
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