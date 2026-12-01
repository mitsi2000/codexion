#include "codexion.h"

static int	init_one_dongle(t_dongle *d, int capacity)
{
	if (heap_init(&d->queue, capacity))
		return (1);
	pthread_mutex_init(&d->mutex, NULL);
	pthread_cond_init(&d->cond, NULL);
	d->taken = 0;
	d->available_at = 0;
	d->seq = 0;
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->cfg.number_of_coders);
	if (!sim->dongles)
		return (1);
	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		if (init_one_dongle(&sim->dongles[i], sim->cfg.number_of_coders))
			return (1);
		sim->dongles_ready++;
		i++;
	}
	return (0);
}

static void	assign_dongles(t_sim *sim, t_coder *c, int i)
{
	int	left;
	int	right;

	left = i;
	right = (i + 1) % sim->cfg.number_of_coders;
	if (left < right)
	{
		c->first = &sim->dongles[left];
		c->second = &sim->dongles[right];
	}
	else
	{
		c->first = &sim->dongles[right];
		c->second = &sim->dongles[left];
	}
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->cfg.number_of_coders);
	if (!sim->coders)
		return (1);
	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compiles = 0;
		sim->coders[i].last_compile = sim->start;
		sim->coders[i].sim = sim;
		assign_dongles(sim, &sim->coders[i], i);
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim)
{
	sim->start = now_ms();
	sim->stop = 0;
	pthread_mutex_init(&sim->state, NULL);
	pthread_mutex_init(&sim->log_mutex, NULL);
	if (init_dongles(sim) || init_coders(sim))
	{
		destroy_sim(sim);
		return (1);
	}
	return (0);
}
