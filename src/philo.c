#include "philo.h"

int	main(int argc, char **argv)
{
	t_program		program;
	t_philo			philos[PHILO_MAX];
	pthread_mutex_t	forks[PHILO_MAX];

	if (argc != 5 && argc != 6)
	{
		print_error(
			"./philo PHILO_COUNT DIE_TIME EAT_TIME SLEEP_TIME (EAT_COUNT)");
		return (1);
	}
	if (!argv_check(argv))
		return (1);
	init_program(&program, philos);
	init_forks(forks, ft_atoi(argv[1]));
	init_philos(philos, &program, forks, argv);
	thread_create(&program, forks);
	destroy_all("", &program, forks);
	return (0);
}
