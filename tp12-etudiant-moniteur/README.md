# TP12 — L'étudiant moniteur

Chapitre 12 : le losange et l'héritage virtuel, puis la composition.

## Versions des outils

| Outil   | Version |
|---------|---------|
| g++     | g++ (Ubuntu 15.2.0-4ubuntu4) 15.2.0 |
| clang++ | Ubuntu clang version 20.1.8 |
| cmake   | cmake version 3.31.6 |
| ninja   | 1.12.1 |
| gdb     | GNU gdb (Ubuntu 16.3-1ubuntu2) 16.3 |
| git     | git version 2.51.0 |

## Construire

    cmake --preset debug
    cmake --build --preset debug

## Partie A — Le losange

| Question | Commande | Observation (à compléter avec VOS résultats) |
|----------|----------|----------------------------------------------|
| A.1 Combien de fois `Personne` est construite ? | `./build/debug/a1_losange` | |
| A.2 `m.nom()` décommenté | `cmake --build --preset debug --target a2_nom_ambigu` | erreur : |
| A.3 `public virtual` sans corriger `Moniteur` | `cmake --build --preset debug --target a3_virtuel_sans_correction` | erreur : |
| A.4 Héritage virtuel corrigé | `./build/debug/a4_virtuel` | `Personne` construite … fois ; `sizeof(Moniteur)` : … (avant) → … (après) |

## Partie B — La composition

    ./build/debug/b_composition

**B.2** Comparez les deux modélisations (que se passe-t-il quand un étudiant devient moniteur
en cours d'année ? quand son contrat se termine ?) :

## Structure

    app/losange.cpp       partie A (une source, des macros)
    app/composition.cpp   partie B
