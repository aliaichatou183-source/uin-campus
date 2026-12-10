#include "notificateur.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

int main() {
    std::cout << "========== NOTIFICATIONS UIN ==========\n";

    // Conteneur d'objets polymorphes.
    std::vector<std::unique_ptr<Notificateur>> canaux;

    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    const std::string_view message =
        "UIN : les resultats du semestre 1 sont "
        "disponibles sur votre espace.";

    // Fonction qui tente un envoi et capture les erreurs.
    const auto tenter = [&](Notificateur& n,
                            std::string_view destinataire) {
        try {
            n.envoyer(destinataire, message);
        }
        catch (const std::exception& erreur) {
            std::cerr << "Echec : " << erreur.what() << '\n';
        }
    };

    std::cout << "\n========== ENVOIS ==========\n";

    // SMS valide.
    tenter(*canaux[0], "+22790123456");

    // SMS invalide : indicatif manquant.
    tenter(*canaux[0], "90123456");

    // Courriel valide.
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");

    // Courriel invalide.
    tenter(*canaux[1], "adresse-invalide");

    std::cout << "\n========== STATISTIQUES ==========\n";

    for (const auto& n : canaux) {
        std::cout << n->canal() << " : "
                  << n->nombreEnvois()
                  << " envoi(s)\n";
    }

    std::cout << "\n========== ACCUSES DE RECEPTION ==========\n";

    for (const auto& n : canaux) {
        // Vérification de la capacité facultative.
        if (const auto* suivi =
                dynamic_cast<const AvecAccuseReception*>(n.get())) {

            std::cout << n->canal()
                      << " : recu = "
                      << std::boolalpha
                      << suivi->accuseRecu(
                             "a.moussa@etudiant.uin.ne")
                      << '\n';
        }
        else {
            std::cout << n->canal()
                      << " : non pris en charge\n";
        }
    }

    return 0;
}
