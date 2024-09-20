/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_message.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:11 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 12:32:15 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_lib.h"
#include "philo.h"
#include <stdio.h>
#include <unistd.h>

char	*ft_strdup(char *s1)
{
	char	*result;
	int		i;

	i = 0;
	while (s1[i])
		++i;
	result = (char *)malloc(i + 1);
	if (!result)
		return (NULL);
	i = -1;
	while (s1[++i])
		result[i] = s1[i];
	result[i] = '\0';
	return (result);
}

static int	basic_pow(int base, unsigned int exponential)
{
	int	result;

	result = 1;
	if (!exponential && base)
		return (result);
	while (exponential--)
		result *= base;
	return (result);
}

static void	colour_settings(int red, int green, int blue)
{
	char	*colour_text;
	int		i;

	colour_text = ft_strdup(COLOUR_STR);
	if (!colour_text)
		return ;
	i = 2;
	while (i > -1)
	{
		colour_text[9 - i] = ((red / basic_pow(10, i)) % 10) + 48;
		colour_text[13 - i] = ((green / basic_pow(10, i)) % 10) + 48;
		colour_text[17 - i] = ((blue / basic_pow(10, i)) % 10) + 48;
		i--;
	}
	write(1, colour_text, 19);
	free(colour_text);
}

void	terminal_message(char *s, int loop_count, int sleep_time, t_colour rgb)
{
	int	i;
	int	j;

	i = -1;
	while (++i < loop_count)
	{
		write(1, "\033[2J\033[H", 7);
		j = 0;
		while (j++ < i)
			write(1, "*", 1);
		write(1, "\n|", 2);
		colour_settings(rgb.red, rgb.green, rgb.blue);
		if (i + 1 != loop_count)
			write(1, s, i);
		else
			write(1, s, i - 1);
		write(1, "\033[0m", 4);
		write(1, "|\n", 2);
		j = 0;
		while (j++ < i)
			write(1, "*", 1);
		write(1, "\n", 1);
		usleep(sleep_time);
	}
	free(s);
}
