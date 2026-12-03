/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:59:50 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:59:52 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <time.h>
# include <errno.h>
# include <limits.h>
# include <string.h>

typedef struct s_sim		t_sim;
typedef struct s_request	t_request;

typedef enum e_scheduler
{
	POLICY_FIFO,
	POLICY_EDF
}	t_scheduler;

typedef struct s_config
{
	int			coder_count;
	long long	time_to_burnout;
	long long	time_to_compile;
	long long	time_to_debug;
	long long	time_to_refactor;
	int			required_compiles;
	long long	dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

struct s_request
{
	struct s_coder	*coder;
	long long		deadline;
	unsigned long	order;
};

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	pthread_cond_t	condition;
	int				available;
	long long		available_at;
	t_request		**heap;
	int				heap_size;
	int				heap_capacity;
	unsigned long	next_order;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
	long long	last_compile_start;
	int			compile_count;
	t_sim		*sim;
}	t_coder;

struct s_sim
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor_thread;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	print_mutex;
	int				stopped;
	long long		start_time;
	int				dongles_initialized;
};

/* time.c */
long long		get_time_ms(void);
struct timespec	realtime_deadline_after(long long duration_ms);
void			sleep_ms(t_sim *sim, long long duration_ms);

/* init.c */
int				initialize_simulation(t_sim *sim);
void			destroy_simulation(t_sim *sim);
void			initialize_coders(t_sim *sim);

/* parse.c */
int				parse_arguments(int argc, char **argv, t_config *config);

/* priority_queue.c */
int				queue_push(t_dongle *dongle, t_request *request,
					t_scheduler scheduler);
t_request		*queue_peek(t_dongle *dongle);
t_request		*queue_pop(t_dongle *dongle, t_scheduler scheduler);
void			queue_remove(t_dongle *dongle, t_request *request,
					t_scheduler scheduler);
void			heap_sift_up(t_dongle *dongle, int index,
					t_scheduler scheduler);
void			heap_sift_down(t_dongle *dongle, int index,
					t_scheduler scheduler);

/* coder.c */
void			*coder_routine(void *arg);
int				create_coders(t_sim *sim);
void			join_coders(t_sim *sim, int count);
int				get_compile_count(t_coder *coder);
void			set_compile_start(t_coder *coder);
void			increment_compile_count(t_coder *coder);

/* dongle.c */
int				take_dongle(t_coder *coder, t_dongle *dongle);
void			release_dongle(t_coder *coder, t_dongle *dongle);
int				take_two_dongles(t_coder *coder);
void			release_two_dongles(t_coder *coder);

/* logger.c */
void			log_message(t_coder *coder, char *message);
void			log_burnout(t_coder *coder);

/* simulation.c */
int				simulation_stopped(t_sim *sim);
void			stop_simulation(t_sim *sim);
int				all_coders_finished(t_sim *sim);

/* monitor.c */
void			*monitor_routine(void *arg);

#endif
