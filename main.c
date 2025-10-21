/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 10:00:00 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/21 12:40:42 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	one_philo_case(t_rules *rules)
{
	printf("0 1 has taken a fork\n");
	usleep(rules->time_to_die);
	printf("%ld 1 died\n", rules->time_to_die);
}

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (parse_args(&rules, argc, argv))
		return (1);
	if (rules.nb_philos == 1)
	{
		one_philo_case(&rules);
		return (0);
	}
	if (init_all(&rules))
	{
		printf("Error: initialization failed\n");
		cleanup(&rules);
		return (1);
	}
	if (start_simulation(&rules))
	{
		printf("Error: simulation failed\n");
		cleanup(&rules);
		return (1);
	}
	cleanup(&rules);
	return (0);
}
