#include "philo.h"

int	get_current_time(void) // in miliseconds
{
	struct timeval	tp;

	gettimeofday(&tp, 0);
	return ((tp.tv_sec * 1000) + (tp.tv_usec / 1000));
}

void	my_usleep(int ms)
{
	int	start;

	start = get_current_time();
	while ((get_current_time() - start) < ms)
		usleep(500);
}
