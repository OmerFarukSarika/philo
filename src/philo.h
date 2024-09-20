/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 11:40:08 by osarikay          #+#    #+#             */
/*   Updated: 2024/09/20 12:41:16 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include "error_lib.h"
# include <pthread.h>
# include <stdlib.h>

# define RST "\033[0m"
# define GREEN "\033[1;32m"
# define WHITE "\033[1;37m"
# define PURPLE "\033[1;38;2;145;125;252m"

# define FORK_STR1 "\xF0\x9F\x8D\xB4\033[38;2;235;227;213m \
has taken a first fork  \xF0\x9F\x8D\xB4\033\033[0m"
# define FORK_STR2 "\xF0\x9F\x8D\xB4\033[38;2;235;227;213m \
has taken a second fork \xF0\x9F\x8D\xB4\033\033[0m"
# define EAT_STR "\xF0\x9F\x8D\x9D\033[1;32m is eating\
 \xF0\x9F\x8D\x9C\033[0m"
# define SLEEP_STR "\xF0\x9F\x9B\x8C\033[38;2;255;193;0m \
is sleeping \xF0\x9F\x98\xB4\033[0m"
# define THINK_STR "\xF0\x9F\xA4\x94\033[38;2;90;178;255m \
is thinking \xF0\x9F\x92\xAD\033[0m"
# define DIED_STR "\xF0\x9F\x92\x80\033[0;31m is died \xF0\x9F\x92\x80\033[0m"

typedef struct s_philo
{
	struct s_simulation	*table;
	pthread_t			thread;
	pthread_mutex_t		*r_chopstick;
	pthread_mutex_t		*l_chopstick;
	uint64_t			id;
	uint64_t			last_eat;
	uint64_t			last_sleep;
	int					eat_count;
	int					sleeping;
	int					eating;
}						t_philo;

typedef struct s_simulation
{
	t_philo				*philos;
	int					retvalue;
	int					t_count;
	int					number_of_philo;
	int					time_to_eat;
	int					time_to_sleep;
	int					number_of_must_eat;
	int					die;
	uint64_t			time_to_die;
	uint64_t			time;
	pthread_mutex_t		die_count;
	pthread_mutex_t		count_eat;
	pthread_mutex_t		eat_last;
	pthread_mutex_t		*chopsticks;
	pthread_mutex_t		is_print;
}						t_simulation;

// check
int						check_args(int ac, char **av);
int						args_count_checker(int ac);
int						args_are_digit(int ac, char **av);
int						invalid_args_check(char **av);

// utils
int						ft_atoi(char *str);
int						error_message(char *str);
int						is_digit(char *str);
void					sync_print(t_philo *philo, char *str);
long					ft_atoi_long(const char *str);

// init
void					chopstick_init(t_philo *philo, t_simulation *table,
							int i);
int						philo_init(t_philo *philo, t_simulation *table, int i);
int						start_mutexes(t_simulation *table);
int						start_simulation(t_simulation *table);
t_simulation			*arg_init(int ac, char **av, t_simulation *table);

// set_table
t_simulation			*set_table(int ac, char **av);

// free
void					free_all(void *_table, int flag);

// routine
void					*philo_routine(void *_philo);
void					philo_eat(t_philo *philo);
void					philo_sleep(t_philo *philo);
void					philo_think(t_philo *philo);

// time
uint64_t				current_time(void);
uint64_t				start_time(t_simulation *table);
void					time_usleep(uint32_t micsec);

// die
int						check_die(t_simulation *table, int i);
void					philo_die_checker(t_simulation *table);
int						must_eating_check(t_simulation *table);

// destroy
void					destroy_mutexes(t_simulation *table, int mutex_count);
void					end_mutexes(t_simulation *table);
void					end_threads(t_simulation *table);

// error message
void					print_limits_error(void);
int						sync_table(void);
void					terminal_message(char *s, int loop_count,
							int sleep_time, t_colour rgb);

#endif
