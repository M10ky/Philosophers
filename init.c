/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:07:00 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/15 07:23:07 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int init_mutexes(t_rules *rules)
{
	int	i;

	if (pthread_mutex_init(&rules->print_mutex, NULL)
		|| pthread_mutex_init(&rules->state_mutex, NULL))
		return (1);

	// Mutex des fourchettes
	rules->forks = malloc(sizeof(pthread_mutex_t) * rules->nb_philos);
	if (!rules->forks)
		return (1);
	i = 0;
	while (i < rules->nb_philos)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL))
			return (1);
		i++;
	}
	return (0);
}

static	int	init_philos(t_rules *rules)
{
	int	i;

	i = 0;
	rules->philos = malloc(sizeof(t_philo) * rules->nb_philos);
	if (!rules->philos)
		return (1);
	while (i < rules->nb_philos)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].meals_count = 0;
		rules->philos[i].last_meal_time = timestamp_ms();
		rules->philos[i].rules = rules;
		if (pthread_mutex_init(&rules->philos[i].meal_mutex, NULL))
			return (1);
        // Attribution des fourchettes gauche et droite
		rules->philos[i].left_fork = &rules->forks[i];
		rules->philos[i].right_fork = &rules->forks[(i + 1) % rules->nb_philos];
		i++;
	}
	return (0);
}

int	init_all(t_rules *rules)
{
	rules->start_time = timestamp_ms();

	if (init_mutexes(rules))
	{
		printf("Error: mutex init failed\n");
		return (1);
	}
	if (init_philos(rules))
	{
		printf("Error: philosopher init failed\n");
		return (1);
	}
	return (0);
}
