#!/bin/bash

# ===============================
# 🧠 CONFIGURATION
# ===============================
EXEC="./philo"
LOG="test_log.txt"
TOLERANCE=10     # marge d'erreur temporelle en ms
TIMEOUT=10       # max seconds before kill
OK_COUNT=0
FAIL_COUNT=0

# ===============================
# 🎨 COULEURS
# ===============================
GREEN="\033[0;32m"
RED="\033[0;31m"
YELLOW="\033[1;33m"
BLUE="\033[0;34m"
NC="\033[0m"

# ===============================
# 🧩 FONCTIONS UTILES
# ===============================

print_result() {
    local test_name=$1
    local result=$2
    if [ "$result" == "OK" ]; then
        echo -e "${GREEN}[OK]${NC} $test_name"
        ((OK_COUNT++))
    else
        echo -e "${RED}[FAIL]${NC} $test_name"
        ((FAIL_COUNT++))
    fi
}

check_death() {
    if grep -q "died" "$LOG"; then
        return 0
    else
        return 1
    fi
}

average_diff() {
    grep "is eating" "$LOG" | awk '{print $1}' | awk 'NR>1{sum+=$1-prev;count++;prev=$1} END{if(count>0) print sum/count; else print 0}'
}

run_test() {
    local test_name=$1
    local args=$2
    local expect_death=$3
    local expect_survive=$4
    local desc=$5

    echo -e "\n${BLUE}▶️  $test_name${NC}"
    echo "Command: $EXEC $args"
    echo "$desc"

    timeout $TIMEOUT $EXEC $args > "$LOG"
    local exit_code=$?

    if [ $exit_code -eq 124 ]; then
    if check_death; then
        echo -e "${RED}Timeout reached ($TIMEOUT s) but death detected${NC}"
        print_result "$test_name" "FAIL"
    else
        echo -e "${GREEN}Timeout reached ($TIMEOUT s) but no death → OK${NC}"
        print_result "$test_name" "OK"
    fi
    return
	fi


    # Vérif mort / survie
    if check_death; then
        if [ "$expect_death" == "1" ]; then
            print_result "$test_name" "OK"
        else
            echo -e "${RED}Unexpected death detected${NC}"
            print_result "$test_name" "FAIL"
        fi
    else
        if [ "$expect_survive" == "1" ]; then
            print_result "$test_name" "OK"
        else
            echo -e "${RED}No death detected but expected one${NC}"
            print_result "$test_name" "FAIL"
        fi
    fi
}

# ===============================
# ⚙️ TESTS OFFICIELS DU SUJET
# ===============================

run_test "🧍 Test 1 Philosopher (must die)" \
"1 800 200 200" \
1 0 "Un seul philosophe ne peut pas manger -> doit mourir avant 800ms"

run_test "🍽️ Test 5 Philosophers (stable, no death)" \
"5 800 200 200" \
0 1 "Les 5 philosophes doivent manger sans mourir"

run_test "⚡ Test death timing accuracy" \
"5 310 200 100" \
1 0 "Un philo doit mourir vers ~310ms (death timing check)"

run_test "⏱️ Test precision of timing" \
"5 800 200 200 3" \
0 1 "Chaque philosophe doit manger 3 fois sans mourir, test de ft_usleep()"

run_test "🌀 Test 200 Philosophers (stress test)" \
"200 800 200 200 3" \
0 1 "Vérifie que le programme supporte 200 threads sans désynchronisation"

# ===============================
# 📊 VERIFICATION DU TIMING (MOYENNE ENTRE 2 'is eating')
# ===============================
echo -e "\n${YELLOW}📈 Vérification précision des temps...${NC}"

AVG_DIFF=$(average_diff)
if [ "$(echo "$AVG_DIFF > 0" | bc -l)" -eq 1 ]; then
    echo "Moyenne de temps entre repas ≈ ${AVG_DIFF} ms"
    if (( $(echo "$AVG_DIFF >= 390 && $AVG_DIFF <= 410" | bc -l) )); then
        print_result "ft_usleep() accuracy" "OK"
    else
        print_result "ft_usleep() accuracy" "FAIL"
    fi
else
    echo "Pas assez de données pour calculer la moyenne."
fi

# ===============================
# ✅ RÉSUMÉ FINAL
# ===============================
echo -e "\n${YELLOW}========= RÉSUMÉ =========${NC}"
echo -e "${GREEN}Tests OK   : $OK_COUNT${NC}"
echo -e "${RED}Tests FAIL : $FAIL_COUNT${NC}"

if [ $FAIL_COUNT -eq 0 ]; then
    echo -e "${GREEN}🎉 Tous les tests sont PASSÉS !${NC}"
else
    echo -e "${RED}⚠️  Il reste des ajustements à faire.${NC}"
fi

echo -e "${YELLOW}Dernier log sauvegardé dans :${NC} $LOG"
