/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 12:06:43 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/13 14:54:36 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int ft_isdigit_str(char *str)
{
    int i = 0;

    if (!str[i])
        return (0);
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return (0);
        i++;
    }
    return (1);
}

static long ft_atol(char *str)
{
    long res = 0;
    int i = 0;

    while (str[i] && (str[i] >= '0' && str[i] <= '9'))
    {
        res = res * 10 + (str[i] - '0');
        i++;
    }
    return (res);
}

int parse_args(t_rules *rules, int argc, char **argv)
{
	int i;

	i = 1;
    if (argc != 5 && argc != 6)
    {
        printf("Error: wrong number of arguments\n");
        return (1);
    }

	while (i < argc)
	{
		if (!ft_isdigit_str(argv[i]))
        {
            printf("Error: arguments must be positive numbers\n");
            return (1);
        }
		i++;
	}


    // for (int i = 1; i < argc; i++)
    // {
    //     if (!ft_isdigit_str(argv[i]))
    //     {
    //         printf("Error: arguments must be positive numbers\n");
    //         return (1);
    //     }
    // }

    rules->nb_philos = (int)ft_atol(argv[1]);
    rules->time_to_die = ft_atol(argv[2]);
    rules->time_to_eat = ft_atol(argv[3]);
    rules->time_to_sleep = ft_atol(argv[4]);
    rules->must_eat_count = (argc == 6) ? (int)ft_atol(argv[5]) : -1;
    rules->simulation_over = 0;

    if (rules->nb_philos <= 0 || rules->time_to_die <= 0
        || rules->time_to_eat <= 0 || rules->time_to_sleep <= 0)
    {
        printf("Error: invalid argument value\n");
        return (1);
    }
    return (0);
}
