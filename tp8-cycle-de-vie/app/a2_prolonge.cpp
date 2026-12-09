// A.2 : prolongation de la durée de vie d'un temporaire.
// Cible a2_prolonge  : avec const  -> compile et s'exécute.
// Cible a2_sans_const : sans const -> ERREUR DE COMPILATION attendue.
#include "cycle/traceur.hpp"

int main()
{
#ifdef SANS_CONST
    cycle::Traceur& ref = cycle::Traceur{"prolongé"}; // erreur : un temporaire ne se lie pas à T&
#else
    const cycle::Traceur& ref = cycle::Traceur{"prolongé"};
#endif
    (void)ref;
    std::println("avant la fin du bloc");
}
