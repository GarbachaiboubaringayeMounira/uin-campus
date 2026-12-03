# TP7 — La carte de campus

Classe `CarteCampus` conçue autour de ses invariants (chapitre 7).

## Versions des outils

| Outil   | Version |
|---------|---------|
| g++     | g++ (Ubuntu 15.2.0-4ubuntu4) 15.2.0 |
| clang++ | Ubuntu clang version 20.1.8 |
| cmake   | cmake version 3.31.6 |
| ninja   | 1.12.1 |
| gdb     | GNU gdb (Ubuntu 16.3-1ubuntu2) 16.3 |
| git     | git version 2.51.0 |

## Construire et exécuter

    cmake --preset debug
    cmake --build --preset debug
    ./build/debug/carte

Le programme se termine volontairement par une erreur (carte sans numéro) : code de retour 1.

## Questions de conception (à rédiger avec vos mots)

1. **Invariants** : numéro et matricule non vides ; solde >= 0 ; solde = recharges - paiements
   de l'historique ; dernier `soldeApres` = solde courant.
2. **Solde insuffisant -> `false`, montant négatif -> exception** :
3. **Pas de `setSolde`** :
4. **Historique : `struct` ou `class` ?** :

## Structure

    include/carte/carte_campus.hpp   enum TypeOperation, struct Operation, class CarteCampus
    src/carte_campus.cpp             implémentation
    app/main.cpp                     programme de démonstration
