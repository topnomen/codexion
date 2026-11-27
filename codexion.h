/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: topnomen <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:00 by topnomen          #+#    #+#             */
/*   Updated: 2026/11/28 00:20:00 by topnomen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <errno.h>

/* Les macros système homonymes sont remplacées par celles du sujet. */
# ifdef SCHED_FIFO
#  undef SCHED_FIFO
# endif
# ifdef SCHED_EDF
#  undef SCHED_EDF
# endif
# define SCHED_FIFO 0
# define SCHED_EDF 1

typedef struct s_simulation	t_simulation;

typedef struct s_waiter
{
	int		coder_id;
	long	priority;
	long	arrival_order;
	long	deadline;
}	t_waiter;

typedef struct s_heap
{
	t_waiter	*items;
	int			size;
	int			capacity;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	int				available;
	long			cooldown_until;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			*waiters;
	t_simulation	*sim;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	long			last_compile_start;
	int				compile_count;
	pthread_mutex_t	state_mutex;
	t_dongle		*left;
	t_dongle		*right;
	t_simulation	*sim;
}	t_coder;

struct s_simulation
{
	int				number_of_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				number_of_compiles_required;
	long			dongle_cooldown;
	int				scheduler;
	t_coder			*coders;
	t_dongle		*dongles;
	int				stop;
	long			start_time;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	long			arrival_counter;
	pthread_mutex_t	arrival_mutex;
};

int			parse_long(const char *text, long *value);
int			parse_args(int argc, char **argv, t_simulation *sim);
long		now_ms(void);
int			init_simulation(t_simulation *sim);
int			init_arrays(t_simulation *sim);
int			init_dongles(t_simulation *sim);
int			init_coders(t_simulation *sim);
void		free_arrays(t_simulation *sim);
void		destroy_dongles(t_simulation *sim, int count);
void		destroy_simulation(t_simulation *sim);
t_heap		*heap_create(int capacity);
void		heap_destroy(t_heap *heap);
int			waiter_less(t_waiter left, t_waiter right);
void		sift_up(t_heap *heap, int index);
void		sift_down(t_heap *heap, int index);
int			heap_insert(t_heap *heap, t_waiter waiter);
int			heap_extract_min(t_heap *heap, t_waiter *waiter);

t_waiter	*heap_peek(t_heap *heap);

int			wait_for_dongle(t_coder *coder, t_dongle *dongle);
int			take_dongle(t_coder *coder, t_dongle *dongle);
void		release_dongle(t_coder *coder, t_dongle *dongle);
int			should_stop(t_simulation *sim);
void		broadcast_all(t_simulation *sim);
void		request_stop(t_simulation *sim);
int			all_done(t_simulation *sim);
void		complete_compile(t_coder *coder);
int			acquire_pair(t_coder *coder);
void		release_pair(t_coder *coder);
int			begin_compile(t_coder *coder);
int			build_log(t_coder *coder, const char *message,
				long timestamp, char *buffer);
void		write_line(const char *buffer, int length);
void		log_state(t_coder *coder, const char *message);
int			log_burnout(t_coder *coder);
void		*coder_routine(void *argument);
void		*monitor_routine(void *argument);

#endif
