/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_table.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:19 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:40:20 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

t_simulation	*set_table(int ac, char **av)
{
	t_simulation	*table;

	table = malloc(sizeof(t_simulation));
	if (!table)
		return (NULL);
	table = arg_init(ac, av, table);
	table->philos = malloc(sizeof(t_philo) * table->number_of_philo);
	if (!table->philos)
	{
		free_all(table, 1);
		return (NULL);
	}
	table->chopsticks = malloc(sizeof(pthread_mutex_t)
			* table->number_of_philo);
	if (!table->chopsticks)
	{
		free_all(table, 2);
		return (NULL);
	}
	table->time = current_time();
	table->die = 0;
	return (table);
}
