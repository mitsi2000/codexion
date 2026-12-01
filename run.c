#include "codexion.h"

static void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

int	run_simulation(t_sim *sim)
{
	int			i;
	int			n;
	pthread_t	monitor;

	n = sim->cfg.number_of_coders;
	i = 0;
	while (i < n && !pthread_create(&sim->coders[i].thread, NULL,
			coder_routine, &sim->coders[i]))
		i++;
	if (i < n || pthread_create(&monitor, NULL, monitor_routine, sim))
	{
		set_stop(sim);
		wake_all(sim);
		join_coders(sim, i);
		return (1);
	}
	pthread_join(monitor, NULL);
	join_coders(sim, n);
	return (0);
}

void	destroy_sim(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->dongles_ready)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		heap_free(&sim->dongles[i].queue);
		i++;
	}
	free(sim->dongles);
	free(sim->coders);
	pthread_mutex_destroy(&sim->state);
	pthread_mutex_destroy(&sim->log_mutex);
}
