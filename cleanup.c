/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 12:06:19 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/27 12:12:27 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_rules *rules)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_destroy(&rules->philos[i].meal_mutex);
		i++;
	}
	while (j < rules->nb_philos)
	{
		pthread_mutex_destroy(&rules->forks[j]);
		j++;
	}
	pthread_mutex_destroy(&rules->print_mutex);
	pthread_mutex_destroy(&rules->state_mutex);
	free(rules->forks);
	free(rules->philos);
}
