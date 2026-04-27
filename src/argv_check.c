#include "philo.h"

int	ft_atoi(const char *nptr)
{
	int	num;
	int	i;

	i = 0;
	while (nptr[i] == ' ' || nptr[i] == '\t' || nptr[i] == '\n'
		|| nptr[i] == '\v' || nptr[i] == '\f' || nptr[i] == '\r')
		i++;
	if (nptr[i] == '-')
		return (-1);
	else if (nptr[i] == '+')
		i++;
	num = 0;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		num = (num * 10) + (nptr[i] - '0');
		i++;
	}
	if (nptr[i])
		return (-1);
	return (num);
}

int	is_integer(const char *str, long long num, int i, int sign)
{
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		num = num * 10 + (str[i] - '0');
		if ((sign == 1 && num > INT_MAX) || (sign == -1 && - num < INT_MIN))
			return (0);
		i++;
	}
	return (1);
}

int	argv_check(char **argv)
{
	if (!is_integer(argv[1], 0, 0, 1) || !is_integer(argv[2], 0, 0, 1)
		|| !is_integer(argv[3], 0, 0, 1) || !is_integer(argv[4], 0, 0, 1))
	{
		print_error("All arguments must be positive integers");
		return (0);
	}
	if (ft_atoi(argv[1]) < 1 || ft_atoi(argv[2]) < 1
		|| ft_atoi(argv[3]) < 1 || ft_atoi(argv[4]) < 1)
	{
		print_error("All arguments must be positive integers");
		return (0);
	}
	if (ft_atoi(argv[1]) > PHILO_MAX)
	{
		print_error("Try increasing PHILO_MAX");
		return (0);
	}
	if (argv[5] && ft_atoi(argv[5]) < 1)
	{
		print_error("All arguments must be positive integers");
		return (0);
	}
	return (1);
}
