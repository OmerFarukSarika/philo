/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:00 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:40:01 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_simulation	*table;

	if (check_args(ac, av) == 0)
		return (1);
	table = set_table(ac, av);
	if (table != NULL)
	{
		table->retvalue = start_mutexes(table);
		if (table->retvalue < 4)
		{
			destroy_mutexes(table, table->retvalue);
			free_all(table, 3);
			error_message("Mutex could not be created.\n");
			return (0);
		}
		if (table->number_of_philo > 0)
		{
			start_simulation(table);
			end_threads(table);
		}
	}
	return (0);
}
