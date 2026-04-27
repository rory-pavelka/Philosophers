#include "philo.h"

void	destroy_all(char *message, t_program *program, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	if (message[0])
		print_error(message);
	pthread_mutex_destroy(&program->write_lock);
	pthread_mutex_destroy(&program->meal_lock);
	pthread_mutex_destroy(&program->dead_lock);
	while (i < program->philos[0].num_of_philos)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
}
