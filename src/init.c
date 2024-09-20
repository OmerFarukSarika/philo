/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:39:55 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:39:56 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

t_simulation	*arg_init(int ac, char **av, t_simulation *table)
{
	table->number_of_philo = ft_atoi(av[1]);
	table->time_to_die = ft_atoi(av[2]);
	table->time_to_eat = ft_atoi(av[3]);
	table->time_to_sleep = ft_atoi(av[4]);
	table->number_of_must_eat = -1;
	if (ac == 6)
		table->number_of_must_eat = ft_atoi(av[5]);
	return (table);
}

int	philo_init(t_philo *philo, t_simulation *table, int i)
{
	static int	x;

	philo->id = i + 1;
	philo->table = table;
	philo->eat_count = 0;
	philo->last_eat = current_time();
	if (pthread_mutex_init(&table->chopsticks[i], NULL) == 0)
		x++;
	else
	{
		while (x >= 0)
		{
			if (x == 0)
				return (0);
			pthread_mutex_destroy(&table->chopsticks[x--]);
		}
	}
	return (1);
}

void	chopstick_init(t_philo *philo, t_simulation *table, int i)
{
	if (i == 0)
		philo->r_chopstick = table->chopsticks + (table->number_of_philo - 1);
	else
		philo->r_chopstick = &table->chopsticks[i - 1];
	philo->l_chopstick = &table->chopsticks[i];
}
