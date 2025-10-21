/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:05:39 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/21 10:59:43 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_rules *rules)
{
	int		i;
	long	now;

	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->philos[i].meal_mutex);
		now = timestamp_ms();
		if (now - rules->philos[i].last_meal_time >= rules->time_to_die + 1)
		{
			print_log(&rules->philos[i], "died", 1);
			pthread_mutex_unlock(&rules->philos[i].meal_mutex);
			return (1);
		}
		pthread_mutex_unlock(&rules->philos[i].meal_mutex);
		i++;
	}
	return (0);
}

static int	check_all_done(t_rules *rules)
{
	int	i;
	int	all_done;

	all_done = 1;
	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->philos[i].meal_mutex);
		if (rules->philos[i].meals_count < rules->must_eat_count)
			all_done = 0;
		pthread_mutex_unlock(&rules->philos[i].meal_mutex);
		i++;
	}
	return (all_done);
}

void	*monitor(void *arg)
{
	t_rules	*rules;

	rules = (t_rules *)arg;
	while (1)
	{
		if (check_death(rules))
			return (NULL);
		if (rules->must_eat_count > 0 && check_all_done(rules))
		{
			pthread_mutex_lock(&rules->state_mutex);
			rules->simulation_over = 1;
			pthread_mutex_unlock(&rules->state_mutex);
			return (NULL);
		}
		usleep(2000);
	}
	return (NULL);
}
