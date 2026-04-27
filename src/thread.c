#include "philo.h"

void	thread_create(t_program *program, pthread_mutex_t *forks)
{
	pthread_t	observer;
	int			i;

	i = 0;
	while (i < program->philos[0].num_of_philos)
	{
		if (pthread_create(&program->philos[i].thread, NULL,
				&philo_routine, &program->philos[i]) != 0)
			destroy_all("Failed to create a philosopher", program, forks);
		i++;
	}
	if (pthread_create(&observer, NULL, &monitor, program->philos) != 0)
		destroy_all("Failed to create a monitor", program, forks);
	if (pthread_join(observer, NULL) != 0)
		destroy_all("Failed to join a monitor", program, forks);
	i = 0;
	while (i < program->philos[0].num_of_philos)
	{
		if (pthread_join(program->philos[i].thread, NULL) != 0)
			destroy_all("Failed to join a philosopher", program, forks);
		i++;
	}
}
