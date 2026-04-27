#pragma once

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <limits.h>

#ifndef PHILO_MAX
#define PHILO_MAX 420
#endif

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				eating;
	int				meals_eaten;
	int				last_meal;
	int				num_of_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				num_times_must_eat;
	int				start_time;
	int				*dead;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*write_lock;
	pthread_mutex_t	*dead_lock;
	pthread_mutex_t	*meal_lock;
}	t_philo;

typedef struct s_program
{
	int				dead_flag;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	meal_lock;
	t_philo			*philos;
}	t_program;

int		ft_atoi(const char *nptr);

int		argv_check(char **argv);

void	init_program(t_program *program, t_philo *philos);
void	init_forks(pthread_mutex_t *forks, int forks_count);
void	init_philos(t_philo *philos, t_program *program,
			pthread_mutex_t *forks, char **argv);

void	thread_create(t_program *program, pthread_mutex_t *forks);
void	*monitor(void *ptr);
void	*philo_routine(void *ptr);

int		eat(t_philo *philo);
int		dead_loop(t_philo *philo);

void	destroy_all(char *message, t_program *program, pthread_mutex_t *forks);

int		get_current_time(void);
void	my_usleep(int ms);

void	print_message(char *message, int start_time, int id, t_philo *philo);
void	print_error(char *message);
