#!/usr/bin/env bash
# TP6, partie A : bibliothèques statique et dynamique construites à la main.
# À lancer depuis le dossier partie_a :   bash executer_partie_a.sh
# Conseil : tapez d'abord chaque commande vous-même, ce script sert à vérifier.

set -u
CXX="${CXX:-g++}"
FLAGS="-std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion ${EXTRA:-}"
INC="-Iinclude"

titre() { printf '\n=== %s ===\n' "$1"; }
cmd()   { printf '$ %s\n' "$*"; "$@"; }

rm -rf statique dynamique obj
mkdir -p statique dynamique obj

titre "A.1  Bibliothèque statique libuincalculs.a"
cmd $CXX $FLAGS $INC -c src/regles.cpp  -o obj/regles.o
cmd $CXX $FLAGS $INC -c src/calculs.cpp -o obj/calculs.o
cmd ar rcs statique/libuincalculs.a obj/regles.o obj/calculs.o
cmd ar t statique/libuincalculs.a
cmd $CXX $FLAGS $INC utilisation.cpp -Lstatique -luincalculs -o utilisation_statique
cmd ./utilisation_statique

titre "A.2  Bibliothèque dynamique libuincalculs.so"
cmd $CXX $FLAGS $INC -fPIC -shared src/regles.cpp src/calculs.cpp -o dynamique/libuincalculs.so
cmd $CXX $FLAGS $INC utilisation.cpp -Ldynamique -luincalculs -o utilisation_dynamique
echo "--- sans LD_LIBRARY_PATH (une erreur est ATTENDUE) :"
./utilisation_dynamique || echo "(code de retour $?)"
echo "--- avec LD_LIBRARY_PATH :"
LD_LIBRARY_PATH=dynamique ./utilisation_dynamique

titre "A.3  Tailles des deux exécutables"
cmd ls -l utilisation_statique utilisation_dynamique statique/libuincalculs.a dynamique/libuincalculs.so

titre "A.4  Symboles de calculs.o (T = défini, U = non défini)"
nm -C obj/calculs.o | grep -E " [TU] " | head -25
echo "--- seulement sqrt et pow :"
nm -C obj/calculs.o | grep -E " U (sqrt|pow)"

titre "A.5  ldd sur l'exécutable dynamique"
LD_LIBRARY_PATH=dynamique ldd utilisation_dynamique | grep -E "uincalculs|libstdc|libm"

titre "A.6  Nom décoré de uin::arrondir"
nm obj/calculs.o | grep arrondir
nm obj/calculs.o | grep arrondir | awk '{print $3}' | head -1 | c++filt
