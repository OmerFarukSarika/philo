/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:32 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:56:39 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

int	is_digit(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	error_message(char *str)
{
	printf("%s", str);
	return (0);
}

int	ft_atoi(char *str)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		res = res * 10;
		res += str[i] - '0';
		i++;
	}
	return (res);
}

long	ft_atoi_long(const char *str)
{
	long	res;
	long	sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	while (str[i])
	{
		while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (str[i] == '+' || str[i] == '-')
		{
			if (str[i] == '-')
				sign = -1;
			i++;
		}
		while (str[i] >= '0' && str[i] <= '9')
		{
			res = (res * 10) + str[i] - 48;
			i++;
		}
		return (res * sign);
	}
	return (0);
}

void	sync_print(t_philo *philo, char *str)
{
	uint64_t	i;

	i = start_time(philo->table) / 1000;
	pthread_mutex_lock(&philo->table->is_print);
	pthread_mutex_lock(&philo->table->die_count);
	if (!philo->table->die)
		printf(WHITE "%-7llu" RST PURPLE "%-5llu" RST GREEN " %s\n",
			i, philo->id, str);
	pthread_mutex_unlock(&philo->table->die_count);
	pthread_mutex_unlock(&philo->table->is_print);
}
