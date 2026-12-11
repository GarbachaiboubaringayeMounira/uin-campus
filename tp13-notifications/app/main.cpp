#include "notif/notificateur.hpp"

#include <exception>
#include <memory>
#include <print>
#include <string_view>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<uin::Notificateur>> canaux;
    canaux.push_back(std::make_unique<uin::NotificateurSMS>());
    canaux.push_back(std::make_unique<uin::NotificateurCourriel>());

    const std::string_view message =
        "UIN : les résultats du semestre 1 sont disponibles sur votre espace.";

    const auto tenter = [&](uin::Notificateur& n, std::string_view destinataire,
                            std::string_view texte) {
        try {
            n.envoyer(destinataire, texte);
        } catch (const std::exception& e) {
            std::println(stderr, "Échec : {}", e.what());
        }
    };

    tenter(*canaux[0], "+22790123456", message);
    tenter(*canaux[0], "90123456", message); // indicatif manquant
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne", message);
    tenter(*canaux[1], "adresse-invalide", message);
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne", ""); // message vide

    std::println("\nStatistiques :");
    for (const auto& n : canaux) {
        std::println("  {:<9} {} envoi(s)", n->canal(), n->nombreEnvois());
    }

    std::println("\nAccusés de réception :");
    for (const auto& n : canaux) {
        // dynamic_cast s'applique à un pointeur brut observateur : d'où n.get().
        if (const auto* suivi = dynamic_cast<const uin::AvecAccuseReception*>(n.get())) {
            std::println("  {} : reçu = {}", n->canal(), suivi->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::println("  {} : non pris en charge", n->canal());
        }
    }
}
