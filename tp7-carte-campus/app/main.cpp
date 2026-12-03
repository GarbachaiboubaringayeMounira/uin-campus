#include "carte/carte_campus.hpp"

#include <cstdlib>
#include <exception>
#include <print>
#include <stdexcept>

namespace {

void afficherHistorique(const uin::CarteCampus& carte)
{
    std::println("\nHistorique de la carte {} :", carte.numero());
    for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
        std::println("{:<14} {:>+8} F   solde {:>7} F", libelle,
                     type == uin::TypeOperation::Recharge ? montant : -montant, soldeApres);
    }
}

} // namespace

int main()
{
    try {
        uin::CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafétéria")) {
            std::println("Paiement de 1 500 F refusé");
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::println("Paiement de 4 000 F refusé : solde insuffisant ({} F)", carte.solde());
        }

        // Un montant invalide est une erreur de l'appelant : exception.
        try {
            carte.recharger(-500);
        } catch (const std::invalid_argument& e) {
            std::println("Erreur attendue : {}", e.what());
        }

        afficherHistorique(carte);

        // Une carte bloquée refuse les opérations ; une fois débloquée, elle refonctionne.
        carte.bloquer();
        try {
            carte.recharger(1'000);
        } catch (const std::logic_error& e) {
            std::println("\nErreur attendue : {}", e.what());
        }
        carte.debloquer();
        carte.recharger(1'000);
        std::println("Après déblocage et recharge de 1 000 F : solde {} F", carte.solde());

        // Une carte sans numéro est refusée dès la construction.
        const uin::CarteCampus invalide{"", "UIN-2026-002"};
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
