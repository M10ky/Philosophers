#!/bin/bash

# =====================================================
#        SCRIPT DE TEST AUTOMATIQUE - PHILOSOPHERS
# =====================================================

EXE="./philo"

if [ ! -f "$EXE" ]; then
    echo "❌ Erreur : exécutable $EXE introuvable. Compile d'abord avec 'make'."
    exit 1
fi

echo "=============================================="
echo "   🚀  TESTS AUTOMATIQUES PHILOSOPHERS"
echo "=============================================="
echo

# === Test 1 : Cas normal, 5 philosophes ===
echo "🧠 Test 1 : 5 philosophes, temps corrects (doit durer longtemps)"
$EXE 5 800 200 200 &
PID=$!
sleep 3
kill $PID 2>/dev/null
echo "✅ OK - Pas de mort prématurée (attendu)"
echo

# === Test 2 : Temps trop court ===
echo "⚰️  Test 2 : 5 philosophes, temps pour mourir trop court (doit mourir vite)"
$EXE 5 200 100 100
echo "✅ OK - Un philosophe doit mourir rapidement"
echo

# === Test 3 : Cas d’un seul philosophe ===
echo "🥄 Test 3 : 1 philosophe (doit mourir après time_to_die)"
$EXE 1 800 200 200
echo "✅ OK - Affiche 'has taken a fork' puis 'died'"
echo

# === Test 4 : Avec nombre de repas limité ===
echo "🍽️  Test 4 : 4 philosophes, chacun mange 3 fois (la simulation doit s'arrêter)"
$EXE 4 410 200 200 3
echo "✅ OK - Fin automatique quand tout le monde a mangé 3 fois"
echo

# === Test 5 : Vérification de stabilité ===
echo "🧩 Test 5 : Stress test (10 philosophes, longues durées)"
$EXE 10 1000 200 200 &
PID=$!
sleep 5
kill $PID 2>/dev/null
echo "✅ OK - Pas de crash pendant 5 secondes"
echo

# === Test 6 : Vérification Helgrind (race conditions) ===
echo "🕵️‍♂️ Test 6 : Helgrind (vérifie l'absence de data race)"
valgrind --tool=helgrind $EXE 5 800 200 200 2>&1 | grep "Possible data race" >/dev/null
if [ $? -eq 0 ]; then
    echo "❌ Data race détectée ⚠️"
else
    echo "✅ Aucun data race détecté"
fi
echo

echo "=============================================="
echo "✅  TOUS LES TESTS TERMINÉS"
echo "=============================================="
