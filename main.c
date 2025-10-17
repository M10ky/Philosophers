/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miokrako <miokrako@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 10:00:00 by miokrako          #+#    #+#             */
/*   Updated: 2025/10/13 13:19:21 by miokrako         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Cas spécial : un seul philosophe → il prend une fourchette, puis meurt
*/
static void one_philo_case(t_rules *rules)
{
    printf("0 1 has taken a fork\n");
    ft_usleep(rules->time_to_die, rules);
    printf("%ld 1 died\n", rules->time_to_die);
}

/*
** Fonction principale du programme
*/
int main(int argc, char **argv)
{
    t_rules rules;

    // 1️⃣ Vérification et parsing des arguments
    if (parse_args(&rules, argc, argv))
        return (1);

    // 2️⃣ Cas particulier : 1 seul philosophe
    if (rules.nb_philos == 1)
    {
        one_philo_case(&rules);
        return (0);
    }

    // 3️⃣ Initialisation des structures et mutex
    if (init_all(&rules))
    {
        printf("Error: initialization failed\n");
        cleanup(&rules);
        return (1);
    }

    // 4️⃣ Lancement de la simulation
    if (start_simulation(&rules))
    {
        printf("Error: simulation failed\n");
        cleanup(&rules);
        return (1);
    }

    // 5️⃣ Nettoyage final (mutex & malloc)
    cleanup(&rules);

    return (0);
}
