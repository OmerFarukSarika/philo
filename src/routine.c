/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:15 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:44:44 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <sys/time.h>
#include <unistd.h>

void	philo_eat(t_philo *philo)
{
	if (philo->eat_count == philo->table->number_of_must_eat)
		return ;
	pthread_mutex_lock(philo->r_chopstick);
	sync_print(philo, FORK_STR1);
	pthread_mutex_lock(philo->l_chopstick);
	sync_print(philo, FORK_STR2);
	sync_print(philo, EAT_STR);
	pthread_mutex_lock(&philo->table->count_eat);
	philo->eat_count++;
	pthread_mutex_unlock(&philo->table->count_eat);
	pthread_mutex_lock(&philo->table->eat_last);
	philo->last_eat = current_time();
	pthread_mutex_unlock(&philo->table->eat_last);
	time_usleep(philo->table->time_to_eat * 1000);
	pthread_mutex_unlock(philo->r_chopstick);
	pthread_mutex_unlock(philo->l_chopstick);
}

int	is_die(t_philo *philo)
{
	int	die;

	pthread_mutex_lock(&philo->table->die_count);
	die = philo->table->die;
	pthread_mutex_unlock(&philo->table->die_count);
	return (die);
}

void	philo_sleep(t_philo *philo)
{
	if ((philo->eat_count == philo->table->number_of_must_eat) || is_die(philo))
		return ;
	sync_print(philo, SLEEP_STR);
	time_usleep(philo->table->time_to_sleep * 1000);
}

void	philo_think(t_philo *philo)
{
	if ((philo->eat_count == philo->table->number_of_must_eat) || is_die(philo))
		return ;
	sync_print(philo, THINK_STR);
}

void	*philo_routine(void *_philo)
{
	t_philo	*philo;

	philo = (t_philo *)_philo;
	if (philo->id % 2 == 0)
		usleep(3000);
	pthread_mutex_lock(&philo->table->eat_last);
	philo->last_eat = current_time();
	pthread_mutex_unlock(&philo->table->eat_last);
	while (!is_die(philo))
	{
		philo_eat(philo);
		philo_sleep(philo);
		philo_think(philo);
	}
	return (NULL);
}
