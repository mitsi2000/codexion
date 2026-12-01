#include "codexion.h"

static int	can_take(t_dongle *d, int id)
{
	return (d->queue.size > 0 && d->queue.data[0].coder_id == id
		&& !d->taken && now_ms() >= d->available_at);
}

static void	wait_turn(t_sim *sim, t_dongle *d, int id)
{
	struct timespec	ts;

	while (!is_stopped(sim) && !can_take(d, id))
	{
		if (d->queue.data[0].coder_id == id && !d->taken)
		{
			ts.tv_sec = d->available_at / 1000;
			ts.tv_nsec = (d->available_at % 1000) * 1000000L;
			pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
		}
		else
			pthread_cond_wait(&d->cond, &d->mutex);
	}
}

static long	get_deadline(t_sim *sim, t_coder *c)
{
	long	deadline;

	pthread_mutex_lock(&sim->state);
	deadline = c->last_compile + sim->cfg.time_to_burnout;
	pthread_mutex_unlock(&sim->state);
	return (deadline);
}

int	take_dongle(t_sim *sim, t_coder *c, t_dongle *d)
{
	t_request	req;

	req.coder_id = c->id;
	req.key = 0;
	if (sim->cfg.scheduler == EDF)
		req.key = get_deadline(sim, c);
	pthread_mutex_lock(&d->mutex);
	req.seq = d->seq++;
	heap_push(&d->queue, req);
	wait_turn(sim, d, c->id);
	if (is_stopped(sim))
	{
		pthread_mutex_unlock(&d->mutex);
		return (1);
	}
	heap_pop(&d->queue);
	d->taken = 1;
	pthread_mutex_unlock(&d->mutex);
	log_state(sim, c->id, "has taken a dongle");
	return (0);
}

void	release_dongle(t_sim *sim, t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	d->taken = 0;
	d->available_at = now_ms() + sim->cfg.dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}
