/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_lib.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 13:46:44 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 12:29:21 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_LIB_H
# define ERROR_LIB_H

# define COLOUR_STR "\033[38;2;000;000;000m"
# define COUNT_ERROR \
	"    !! The number of argument must be 5 or 6 !!    "
# define INPUT_ERROR \
	"    !! All external inputs must be valid numbers !!    "
# define EXAMPLE_INPUT \
	"   EXAMPLE_INPUT -> ./philo 4 810 400 400 [7]    "

typedef struct s_colour
{
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
}					t_colour;

char				*ft_strdup(char *s1);
#endif
