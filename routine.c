/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:05:20 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/27 12:49:46 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_log(philo, "has taken a fork", 0);
		pthread_mutex_lock(philo->left_fork);
		print_log(philo, "has taken a fork", 0);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_log(philo, "has taken a fork", 0);
		pthread_mutex_lock(philo->right_fork);
		print_log(philo, "has taken a fork", 0);
	}
}

static void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	fork_and_print(t_philo *philo, t_rules *rules)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_time = timestamp_ms();
	philo->meals_count += 1;
	pthread_mutex_unlock(&philo->meal_mutex);
	print_log(philo, "is eating", 0);
	ft_usleep(rules->time_to_eat, rules);
	release_forks(philo);
	usleep(200);
	print_log(philo, "is sleeping", 0);
	ft_usleep(rules->time_to_sleep, rules);
	print_log(philo, "is thinking", 0);
}

void	*routine_philo(void *arg)
{
	t_philo	*philo;
	t_rules	*rules;

	philo = (t_philo *)arg;
	rules = philo->rules;
	if (philo->id % 2 == 0)
		usleep(2000);
	else
		usleep(1000);
	while (1)
	{
		pthread_mutex_lock(&rules->state_mutex);
		if (rules->simulation_over)
		{
			pthread_mutex_unlock(&rules->state_mutex);
			break ;
		}
		pthread_mutex_unlock(&rules->state_mutex);
		fork_and_print(philo, rules);
	}
	return (NULL);
}
