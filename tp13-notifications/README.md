# TP13 — Les notifications de résultats

Chapitre 13 : idiome NVI (interface publique non virtuelle), conteneur d'objets polymorphes
(`std::vector<std::unique_ptr<Notificateur>>`) et capacité facultative testée par `dynamic_cast`.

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
    ./build/debug/notifications

## Questions (à rédiger avec vos mots)

1. **Pourquoi `envoyer` n'est-elle pas virtuelle ?**
2. **Une classe `NotificateurWhatsApp` peut-elle contourner la vérification du destinataire ?**
3. **Le `dynamic_cast` est-il ici justifié ? Pourquoi ?**
4. **Pourquoi `n.get()` dans le `dynamic_cast` ?**

## Structure

    include/notif/notificateur.hpp   Notificateur (NVI), AvecAccuseReception, SMS, Courriel
    src/notificateur.cpp             implémentation
    app/main.cpp                     démonstration
