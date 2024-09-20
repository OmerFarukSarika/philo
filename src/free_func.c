/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_func.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:39:50 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 11:39:51 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	free_all(void *_table, int flag)
{
	t_simulation	*table;

	table = (t_simulation *) _table;
	if (flag == 1)
		free(table);
	if (flag == 2)
	{
		free(table->philos);
		free(table);
	}
	if (flag == 3)
	{
		free(table->chopsticks);
		free(table->philos);
		free(table);
	}
}
