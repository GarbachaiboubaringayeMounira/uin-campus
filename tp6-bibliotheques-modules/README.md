# TP6 — Bibliothèques et modules

Chapitre 6 : organisation du code et modularité.

## Versions des outils

| Outil   | Version |
|---------|---------|
| g++     | g++ (Ubuntu 15.2.0-4ubuntu4) 15.2.0 |
| clang++ | Ubuntu clang version 20.1.8 |
| cmake   | cmake version 3.31.6 |
| ninja   | 1.12.1 |
| gdb     | GNU gdb (Ubuntu 16.3-1ubuntu2) 16.3 |
| git     | git version 2.51.0 |

## Partie A — Bibliothèques à la main (`partie_a/`)

Sources : `regles` et `calculs` de UIN-Campus. Programme d'essai : `utilisation.cpp`.
Le script `executer_partie_a.sh` enchaîne toutes les commandes (A.1 à A.6).

    cd partie_a
    bash executer_partie_a.sh

| Question | Observation (à compléter avec VOS résultats) |
|----------|----------------------------------------------|
| A.1 Bibliothèque statique `libuincalculs.a` (`g++ -c`, `ar rcs`) | |
| A.2 Dynamique `.so` : exécution sans `LD_LIBRARY_PATH` | message d'erreur : |
| A.3 Taille des deux exécutables (`ls -l`) | statique : … octets / dynamique : … octets |
| A.4 `nm -C calculs.o` : pourquoi `sqrt` et `pow` sont en `U` | |
| A.5 `ldd` sur l'exécutable dynamique | |
| A.6 Nom décoré de `uin::arrondir` | `_ZN3uin8arrondirEdi` → `uin::arrondir(double, int)` |

## Partie B — Un module C++20 (`partie_b/`)

    cd partie_b
    cmake -S . -B build -G Ninja
    cmake --build build
    ./build/demo

| Question | Observation |
|----------|-------------|
| B.1 Le programme affiche | `Bien` |
| B.2 Sans `export` devant `namespace uin` | erreur : |
| B.3 Fonction non exportée appelée depuis `main.cpp` | erreur : |
| B.4 Macro `SEUIL` du fragment global visible dans `main.cpp` ? | |
| B.5 (facultatif) `import std;` | |

## Partie C — Temps de compilation (sur le projet UIN-Campus)

    cd ~/uin-campus
    rm -rf build/debug && cmake --preset debug && time cmake --build --preset debug

| Mesure | Temps |
|--------|-------|
| C.1 Construction complète | |
| C.2 Avec en-têtes précompilés (`target_precompile_headers`) | |
| C.3 Après modification de `src/calculs.cpp` | … fichier(s) recompilé(s) |
| C.3 Après modification de `include/uincampus/regles.hpp` | … fichier(s) recompilé(s) |
