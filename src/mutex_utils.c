/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:04 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:40:05 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	start_mutexes(t_simulation *table)
{
	int	mutex_count;

	mutex_count = 0;
	if (pthread_mutex_init(&table->die_count, NULL) == 0)
		mutex_count++;
	if (mutex_count == 1 && pthread_mutex_init(&table->count_eat, NULL) == 0)
		mutex_count++;
	if (mutex_count == 2 && pthread_mutex_init(&table->eat_last, NULL) == 0)
		mutex_count++;
	if (mutex_count == 3 && pthread_mutex_init(&table->is_print, NULL) == 0)
		mutex_count++;
	return (mutex_count);
}

void	end_mutexes(t_simulation *table)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&table->die_count);
	pthread_mutex_destroy(&table->count_eat);
	pthread_mutex_destroy(&table->eat_last);
	pthread_mutex_destroy(&table->is_print);
	if (table->chopsticks)
	{
		while (i < table->number_of_philo)
			pthread_mutex_destroy(&table->chopsticks[i++]);
	}
	free (table->chopsticks);
	free (table->philos);
	free (table);
}

void	destroy_mutexes(t_simulation *table, int mutex_count)
{
	if (mutex_count >= 1)
		pthread_mutex_destroy(&table->die_count);
	if (mutex_count >= 2)
		pthread_mutex_destroy(&table->count_eat);
	if (mutex_count >= 3)
		pthread_mutex_destroy(&table->eat_last);
	if (mutex_count >= 4)
		pthread_mutex_destroy(&table->is_print);
}
