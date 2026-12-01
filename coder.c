#include "codexion.h"

static void	*lonely_coder(t_coder *c)
{
	if (take_dongle(c->sim, c, c->first) == 0)
	{
		while (!is_stopped(c->sim))
			usleep(500);
		release_dongle(c->sim, c->first);
	}
	return (NULL);
}

static int	take_both(t_coder *c)
{
	if (take_dongle(c->sim, c, c->first))
		return (1);
	if (take_dongle(c->sim, c, c->second))
	{
		release_dongle(c->sim, c->first);
		return (1);
	}
	return (0);
}

static void	do_compile(t_coder *c)
{
	t_sim	*sim;

	sim = c->sim;
	pthread_mutex_lock(&sim->state);
	c->last_compile = now_ms();
	pthread_mutex_unlock(&sim->state);
	log_state(sim, c->id, "is compiling");
	precise_sleep(sim, sim->cfg.time_to_compile);
	pthread_mutex_lock(&sim->state);
	c->compiles++;
	pthread_mutex_unlock(&sim->state);
	release_dongle(sim, c->first);
	release_dongle(sim, c->second);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;
	t_sim	*sim;

	c = (t_coder *)arg;
	sim = c->sim;
	if (c->first == c->second)
		return (lonely_coder(c));
	while (1)
	{
		if (take_both(c))
			break ;
		do_compile(c);
		log_state(sim, c->id, "is debugging");
		precise_sleep(sim, sim->cfg.time_to_debug);
		log_state(sim, c->id, "is refactoring");
		precise_sleep(sim, sim->cfg.time_to_refactor);
	}
	return (NULL);
}
