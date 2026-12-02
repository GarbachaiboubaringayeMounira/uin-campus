// Petit programme qui utilise la bibliothèque libuincalculs (regles + calculs).

#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

#include <print>
#include <vector>

int main()
{
    const std::vector<double> notes{12.0, 15.0, 9.5};
    const std::vector<double> coefficients{2.0, 1.0, 3.0};

    const double moyenne = uin::arrondir(uin::moyenne(notes, coefficients));
    std::println("Moyenne pondérée : {:.2f}", moyenne);
    std::println("Mention          : {}", uin::libelle(uin::mentionPour(moyenne)));
}
