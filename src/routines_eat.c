#include "philo.h"

void	lock(t_philo *philo, int first)
{
	if (first)
	{
		if (philo->id % 2 == 0)
			pthread_mutex_lock(philo->r_fork);
		else
			pthread_mutex_lock(philo->l_fork);
	}
	else
	{
		if (philo->id % 2 == 0)
			pthread_mutex_lock(philo->l_fork);
		else
			pthread_mutex_lock(philo->r_fork);
	}
}

void	unlock(t_philo *philo, int locked_second)
{
	if (philo->id % 2 == 0)
		pthread_mutex_unlock(philo->r_fork);
	else
		pthread_mutex_unlock(philo->l_fork);
	if (locked_second)
	{
		if (philo->id % 2 == 0)
			pthread_mutex_unlock(philo->l_fork);
		else
			pthread_mutex_unlock(philo->r_fork);
	}
}

int	take_forks(t_philo *philo)
{
	lock(philo, 1);
	if (dead_loop(philo))
	{
		unlock(philo, 0);
		return (0);
	}
	print_message("has taken a fork", philo->start_time, philo->id, philo);
	if (philo->num_of_philos == 1)
	{
		my_usleep(philo->time_to_die);
		unlock(philo, 0);
		return (0);
	}
	lock(philo, 0);
	if (dead_loop(philo))
	{
		unlock(philo, 1);
		return (0);
	}
	print_message("has taken a fork", philo->start_time, philo->id, philo);
	return (1);
}

void	start_eating(t_philo *philo)
{
	philo->eating = 1;
	pthread_mutex_lock(philo->meal_lock);
	if (dead_loop(philo))
	{
		pthread_mutex_unlock(philo->meal_lock);
		return ;
	}
	print_message("is eating", philo->start_time, philo->id, philo);
	philo->last_meal = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(philo->meal_lock);
	my_usleep(philo->time_to_eat);
}

int	eat(t_philo *philo)
{
	int	has_taken_both_forks;

	if (dead_loop(philo))
		return (0);
	has_taken_both_forks = take_forks(philo);
	if (has_taken_both_forks)
	{
		start_eating(philo);
		unlock(philo, 1);
		return (1);
	}
	return (0);
}
