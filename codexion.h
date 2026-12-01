#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h>
# include <sys/time.h>

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_config
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

typedef struct s_request
{
	long	key;
	long	seq;
	int		coder_id;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				taken;
	long			available_at;
	long			seq;
	t_heap			queue;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compiles;
	long			last_compile;
	t_dongle		*first;
	t_dongle		*second;
	struct s_sim	*sim;
	pthread_t		thread;
}	t_coder;

typedef struct s_sim
{
	t_config		cfg;
	long			start;
	int				stop;
	int				dongles_ready;
	pthread_mutex_t	state;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
}	t_sim;

/* parse.c */
int			parse_positive(const char *str, int *out);
int			parse_scheduler(const char *str, t_scheduler *out);
int			parse_args(int argc, char **argv, t_config *cfg);

/* init.c / run.c */
int			init_sim(t_sim *sim);
int			run_simulation(t_sim *sim);
void		destroy_sim(t_sim *sim);

/* utils.c */
long		now_ms(void);
int			is_stopped(t_sim *sim);
void		set_stop(t_sim *sim);
void		wake_all(t_sim *sim);
void		precise_sleep(t_sim *sim, long ms);

/* log.c */
void		log_state(t_sim *sim, int id, const char *msg);

/* heap.c / heap_pop.c */
int			heap_init(t_heap *h, int capacity);
void		heap_free(t_heap *h);
int			heap_less(t_request *a, t_request *b);
void		heap_swap(t_request *a, t_request *b);
void		heap_push(t_heap *h, t_request r);
void		heap_sift_down(t_heap *h, int i);
t_request	heap_pop(t_heap *h);

/* dongle.c */
int			take_dongle(t_sim *sim, t_coder *c, t_dongle *d);
void		release_dongle(t_sim *sim, t_dongle *d);

/* coder.c / monitor.c */
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);

#endif
