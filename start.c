/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:07:46 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/21 12:38:08 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	create_threads(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		if (pthread_create(&rules->philos[i].thread_id, NULL,
				routine_philo, &rules->philos[i]) != 0)
		{
			printf("Error: failed to create thread %d\n", i + 1);
			return ;
		}
		i++;
		usleep(100);
	}
}

static void	join_threads(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_join(rules->philos[i].thread_id, NULL);
		i++;
	}
}

int	start_simulation(t_rules *rules)
{
	pthread_t	monitor_thread;
	int			i;

	i = 0;
	rules->start_time = timestamp_ms();
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->philos[i].meal_mutex);
		rules->philos[i].last_meal_time = rules->start_time;
		pthread_mutex_unlock(&rules->philos[i].meal_mutex);
		i++;
	}
	create_threads(rules);
	if (pthread_create(&monitor_thread, NULL, monitor, rules) != 0)
	{
		printf("Error: failed to create monitor thread\n");
		return (1);
	}
	join_threads(rules);
	pthread_join(monitor_thread, NULL);
	return (0);
}
