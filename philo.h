/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 08:32:14 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/15 07:54:23 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int				id;
	int				meals_count;
	long			last_meal_time;
	pthread_t		thread_id;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_rules			*rules;
}	t_philo;

typedef struct s_rules
{
	int				nb_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	int				simulation_over;
	long			start_time;

	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	state_mutex;
	t_philo			*philos;
}	t_rules;

void	cleanup(t_rules *rules);
int		init_all(t_rules *rules);
void	*monitor(void *arg);
int		parse_args(t_rules *rules, int argc, char **argv);
void	print_log(t_philo *philo, char *msg, int is_dead);
void	*routine_philo(void *arg);
int		start_simulation(t_rules *rules);
long	timestamp_ms(void);
void	ft_usleep(long duration, t_rules *rules);

#endif
