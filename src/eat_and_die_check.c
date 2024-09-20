/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat_and_die_check.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:39:46 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 12:32:29 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <unistd.h>
#include <sys/time.h>

void	print_limits_error(void)
{
	terminal_message(ft_strdup(INPUT_ERROR), 58, 50000, (t_colour){255, 0, 0});
}

int	sync_table(void)
{
	terminal_message(ft_strdup(COUNT_ERROR), 54, 50000, (t_colour){175, 55,
		55});
	terminal_message(ft_strdup(EXAMPLE_INPUT), 52, 50000, (t_colour){255, 55,
		55});
	return (0);
}

int	must_eating_check(t_simulation *table)
{
	int	i;

	if (table->number_of_must_eat < 0)
		return (0);
	i = 0;
	while (i < table->number_of_philo)
	{
		pthread_mutex_lock(&table->count_eat);
		if (table->philos[i++].eat_count < table->number_of_must_eat)
		{
			pthread_mutex_unlock(&table->count_eat);
			return (0);
		}
		else
			pthread_mutex_unlock(&table->count_eat);
	}
	return (1);
}

int	check_die(t_simulation *table, int i)
{
	while (table->number_of_philo > 0)
	{
		i = -1;
		while (++i < table->number_of_philo)
		{
			pthread_mutex_lock(&table->eat_last);
			if ((current_time() - (table->philos[i].last_eat))
				>= (table->time_to_die * 1000))
			{
				sync_print(&table->philos[i], DIED_STR);
				pthread_mutex_lock(&table->die_count);
				table->die = 1;
				pthread_mutex_unlock(&table->die_count);
				pthread_mutex_unlock(&table->eat_last);
				return (0);
			}
			pthread_mutex_unlock(&table->eat_last);
			usleep(1000);
		}
		if (must_eating_check(table))
			break ;
	}
	return (1);
}

void	philo_die_checker(t_simulation *table)
{
	int	i;

	i = -1;
	if (table->t_count != table->number_of_philo)
		return ;
	if (!(check_die(table, i)))
		return ;
	pthread_mutex_lock(&table->die_count);
	table->die = 1;
	pthread_mutex_unlock(&table->die_count);
}
