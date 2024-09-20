/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:23 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:40:24 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	start_simulation(t_simulation *table)
{
	int	i;

	table->t_count = 0;
	i = -1;
	while (++i < table->number_of_philo)
		if (philo_init(&table->philos[i], table, i) == 0)
			return (error_message("Mutex could not be created.\n"), 0);
	i = -1;
	while (++i < table->number_of_philo)
		chopstick_init(&table->philos[i], table, i);
	i = -1;
	while (++i < table->number_of_philo)
	{
		if (pthread_create(&table->philos[i].thread, NULL,
				philo_routine, table->philos + i) != 0)
		{
			error_message("Thread could not be created.\n");
			break ;
		}
		table->t_count++;
	}
	philo_die_checker(table);
	return (1);
}

void	end_threads(t_simulation *table)
{
	int	i;

	i = -1;
	if (table->t_count == table->number_of_philo)
	{
		while (++i < table->number_of_philo)
		{
			if (table->number_of_philo == 1)
				pthread_detach(table->philos[i].thread);
			if (pthread_join(table->philos[i].thread, NULL) != 0)
				pthread_detach(table->philos[i].thread);
		}
	}
	end_mutexes(table);
}
