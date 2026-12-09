// C : objets dans un std::vector. Quatre variantes, choisies par la macro VARIANTE (1 à 4).
#include "cycle/traceur.hpp"

#include <vector>

#ifndef VARIANTE
#define VARIANTE 1
#endif

int main()
{
    std::println("=== Variante {} ===", VARIANTE);
    {
        std::vector<cycle::Traceur> v;

#if VARIANTE == 2 || VARIANTE == 4
        v.reserve(3);
#endif

#if VARIANTE == 1 || VARIANTE == 2
        v.push_back(cycle::Traceur{"A"});
        v.push_back(cycle::Traceur{"B"});
        v.push_back(cycle::Traceur{"C"});
#else
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
#endif
        std::println("--- fin du bloc : destruction du vecteur ---");
    }
    std::println("Nombre total de copies : {}", cycle::Traceur::nbCopies);
}
