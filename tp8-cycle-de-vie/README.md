# TP8 — Observer le cycle de vie des objets

Chapitre 8 : constructeurs et destructeurs, avec la classe `Traceur`
(construction, copie, destruction affichées).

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

## Les expériences (une cible par question)

| Cible | Question | Ce qu'on observe (à compléter avec VOS résultats) |
|-------|----------|----------------------------------------------------|
| `./build/debug/a1_salle`     | A.1 | ordre : +tableau, +projecteur, Salle prête, cours, Salle fermée, -projecteur, -tableau |
| `./build/debug/a2_prolonge`  | A.2 (avec const) | le temporaire vit jusqu'à la fin du bloc : |
| `cmake --build --preset debug --target a2_sans_const` | A.2 (sans const) | erreur de compilation : |
| `./build/debug/a3_fuite`     | A.3 | construction affichée, jamais la destruction ; LeakSanitizer : |
| `./build/debug/a4_unique`    | A.4 | la destruction a lieu : |
| `./build/debug/b_fragile_echec` | B.1 | |
| `./build/debug/b_fragile_ok`    | B.2 | |
| `./build/debug/c_variante1` à `c_variante4` | C.1 | copies : 1 → ? ; 2 → ? ; 3 → ? ; 4 → ? |

## Réponses aux questions (à rédiger avec vos mots)

- **A.2** :
- **A.3** :
- **A.4** :
- **B.1** (pourquoi le corps du destructeur de `Fragile` n'apparaît pas) :
- **C.2** (d'où viennent les copies de la variante 1) :
- **C.3** (variante la plus efficace) :

## Structure

    include/cycle/traceur.hpp   Trace, Traceur
    app/                        une source par expérience
