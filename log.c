#include "codexion.h"

void	log_state(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
		printf("%ld %d %s\n", now_ms() - sim->start, id, msg);
	pthread_mutex_unlock(&sim->log_mutex);
}
