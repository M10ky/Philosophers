/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:06:03 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/15 07:55:35 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	timestamp_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

void	ft_usleep(long ms, t_rules *rules)
{
	long long	start;
	long long	now;
	long long	elapsed;
	long long	remain;

	start = timestamp_ms();
	while (1)
	{
		pthread_mutex_lock(&rules->state_mutex);
		if (rules->simulation_over)
		{
			pthread_mutex_unlock(&rules->state_mutex);
			break ;
		}
		pthread_mutex_unlock(&rules->state_mutex);
		now = timestamp_ms();
		elapsed = now - start;
		if (elapsed >= ms)
			break ;
		remain = ms - elapsed;
		if (remain > 10)
			usleep(1000);
		else
			usleep(200);
	}
}
