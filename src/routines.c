#include "philo.h"

void	print_message(char *message, int start_time, int id, t_philo *philo)
{
	int	timestamp;

	timestamp = get_current_time() - start_time;
	pthread_mutex_lock(philo->write_lock);
	printf("%i %i %s\n", timestamp, id, message);
	pthread_mutex_unlock(philo->write_lock);
}

void	dream(t_philo *philo)
{
	if (dead_loop(philo))
		return ;
	print_message("is sleeping", philo->start_time, philo->id, philo);
	my_usleep(philo->time_to_sleep);
}

void	think(t_philo *philo)
{
	if (dead_loop(philo))
		return ;
	print_message("is thinking", philo->start_time, philo->id, philo);
}

int	calculate_time_to_die(t_philo *philo)
{
	int	death_time;
	int	time_to_die;

	death_time = philo->last_meal + philo->time_to_die;
	time_to_die = death_time - get_current_time();
	return (time_to_die);
}

void	*philo_routine(void *ptr)
{
	t_philo	*philo;
	int		is_first_iteration;
	int		did_eat;

	philo = (t_philo *)ptr;
	is_first_iteration = 1;
	if (philo->id % 2)
		my_usleep(1);
	while (!dead_loop(philo))
	{
		if (!is_first_iteration)
		{
			while (calculate_time_to_die(philo) > 5)
				my_usleep(1);
		}
		did_eat = eat(philo);
		if (!did_eat)
			return (NULL);
		dream(philo);
		think(philo);
		is_first_iteration = 0;
	}
	return (NULL);
}
