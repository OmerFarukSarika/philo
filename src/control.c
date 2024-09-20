/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:39:40 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:39:41 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_args(int ac, char **av)
{
	if (args_count_checker(ac) && args_are_digit(ac, av))
	{
		if (invalid_args_check(av))
			return (1);
		return (print_limits_error(), 0);
	}
	if (!args_are_digit(ac, av))
		return (print_limits_error(), 0);
	return (sync_table(), 0);
}

int	args_are_digit(int ac, char	**av)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (is_digit(av[i]) == 0)
			return (0);
		i++;
	}
	return (1);
}

int	args_count_checker(int ac)
{
	if (ac < 5 || ac > 6)
		return (0);
	return (1);
}

int	args_outside_limits(char *str)
{
	if (ft_atoi_long(str) > 2147483647 || ft_atoi_long(str) < -2147483648)
		return (1);
	return (0);
}

int	invalid_args_check(char **av)
{
	int	i;

	i = 0;
	while (av[++i])
	{
		if (args_outside_limits(av[i]))
			return (0);
	}
	return (1);
}
