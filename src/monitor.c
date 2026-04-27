#include "philo.h"

int	philosopher_dead(t_philo *philo, int time_to_die)
{
	int	dead;

	pthread_mutex_lock(philo->meal_lock);
	dead = (get_current_time() - philo->last_meal >= time_to_die);
	pthread_mutex_unlock(philo->meal_lock);
	if (dead)
	{
		pthread_mutex_lock(philo->dead_lock);
		*philo->dead = 1;
		pthread_mutex_unlock(philo->dead_lock);
	}
	return (dead);
}

int	check_if_dead(t_philo *philos)
{
	int	i;

	i = 0;
	while (i < philos[0].num_of_philos)
	{
		if (philosopher_dead(&philos[i], philos[i].time_to_die))
		{
			print_message("died", philos[i].start_time, philos[i].id, philos);
			pthread_mutex_lock(philos[0].dead_lock);
			*philos->dead = 1;
			pthread_mutex_unlock(philos[0].dead_lock);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_if_all_ate(t_philo *philos)
{
	int	i;

	i = 0;
	if (philos->num_times_must_eat == -1)
		return (0);
	pthread_mutex_lock(philos->meal_lock);
	while (i < philos[0].num_of_philos)
	{
		if (philos[i].meals_eaten < philos->num_times_must_eat)
		{
			pthread_mutex_unlock(philos->meal_lock);
			return (0);
		}
		i++;
	}
	pthread_mutex_unlock(philos->meal_lock);
	pthread_mutex_lock(philos[0].dead_lock);
	*philos->dead = 1;
	pthread_mutex_unlock(philos[0].dead_lock);
	return (1);
}

void	*monitor(void *x)
{
	t_philo	*philos;

	philos = (t_philo *)x;
	while (1)
	{
		if (check_if_dead(philos) == 1 || check_if_all_ate(philos) == 1)
			break ;
		my_usleep(1);
	}
	return (NULL);
}
