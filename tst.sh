#!/bin/bash

# Couleurs pour le terminal
GREEN="\033[0;32m"
RED="\033[0;31m"
YELLOW="\033[1;33m"
NC="\033[0m"

# Nom de ton exécutable
EXEC="valgrind --tool=helgrind ./philo"

# Fonction pour tester un cas donné
run_test() {
    local nb_philo=$1
    local t_die=$2
    local t_eat=$3
    local t_sleep=$4
    local n_meals=$5
    local desc=$6

    echo -e "\n${YELLOW}--- TEST: $desc ---${NC}"
    echo "Command: $EXEC $nb_philo $t_die $t_eat $t_sleep $n_meals"

    # Exécution avec redirection vers un log temporaire
    $EXEC $nb_philo $t_die $t_eat $t_sleep $n_meals > test_log.txt

    # Si le programme s'arrête immédiatement
    if [ $? -ne 0 ]; then
        echo -e "${RED}❌ Programme crashed or exited unexpectedly${NC}"
        return
    fi

    # Vérifie si un philo est mort
    if grep -q "died" test_log.txt; then
        echo -e "${RED}💀 Philosopher died${NC}"
    else
        echo -e "${GREEN}✅ No philosopher died${NC}"
    fi

    # Vérifie la régularité des temps du philosophe 1
    echo -e "\n${YELLOW}→ Analyse du philosophe 1 :${NC}"
    grep " 1 " test_log.txt | awk '{print $1, $3, $4, $5}'

    echo -e "${YELLOW}→ Différences entre actions :${NC}"
    grep " 1 " test_log.txt | awk '{print $1}' | awk 'NR>1{print $1-prev} {prev=$1}'

    echo -e "${GREEN}--------------------------------------${NC}"
}

# Tests principaux
run_test 5 800 200 200 5 "Test classique (5 philo, 800ms life, stable)"
run_test 5 310 200 200 5 "Test mort inévitable (time_to_die trop court)"
run_test 1 800 200 200 5 "Test 1 philosophe (ne peut pas manger)"
run_test 2 800 200 200 5 "Test 2 philosophes alternés"
run_test 5 800 400 400 3 "Test avec plus long eat/sleep"
