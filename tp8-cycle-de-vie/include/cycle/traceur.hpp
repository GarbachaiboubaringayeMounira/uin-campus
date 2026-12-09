#pragma once

#include <print>
#include <string>
#include <utility>

namespace cycle {

/// Version simple (section 8.2) : affiche +nom à la naissance, -nom à la mort.
struct Trace {
    explicit Trace(std::string nom) : nom_{std::move(nom)} { std::println("+{}", nom_); }
    ~Trace() { std::println("-{}", nom_); }
    std::string nom_;
};

/// Traceur de cycle de vie : affiche construction, COPIE et destruction.
/// Pas de constructeur de déplacement : le chapitre 9 l'ajoutera.
class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)}
    {
        std::println("  + construction de {}", nom_);
    }

    Traceur(const Traceur& autre) : nom_{autre.nom_}
    {
        ++nbCopies;
        std::println("  + copie de {}", nom_);
    }

    ~Traceur() { std::println("  - destruction de {}", nom_); }

    /// Nombre total de copies effectuées depuis le début du programme.
    inline static int nbCopies{0};

private:
    std::string nom_;
};

} // namespace cycle
