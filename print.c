/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:05:51 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/10 12:08:18 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void print_log(t_philo *philo, char *msg, int is_dead)
{
    t_rules *rules = philo->rules;

    pthread_mutex_lock(&rules->print_mutex);
    pthread_mutex_lock(&rules->state_mutex);

    if (!rules->simulation_over)
        printf("%ld %d %s\n", timestamp_ms() - rules->start_time, philo->id, msg);

    if (is_dead)
        rules->simulation_over = 1;

    pthread_mutex_unlock(&rules->state_mutex);
    pthread_mutex_unlock(&rules->print_mutex);
}
