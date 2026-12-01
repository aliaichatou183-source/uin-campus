
#include "carte_campus.hpp"

#include <exception>
#include <print>

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};

        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafeteria")) {
            std::println("Paiement refuse");
        }

        if (!carte.payer(4'000, "Reprographie")) {
            std::println(
                "Paiement de 4 000 F refuse : "
                "solde insuffisant ({} F)",
                carte.solde()
            );
        }

        std::println(
            "\nHistorique de la carte {} :",
            carte.numero()
        );

        for (const auto& operation : carte.historique()) {

            const auto signe =
                operation.type == TypeOperation::Recharge
                ? "+"
                : "-";

            std::println(
                "{} {}{} F | Solde : {} F",
                operation.libelle,
                signe,
                operation.montant,
                operation.soldeApres
            );
        }

        carte.bloquer();

        carte.recharger(1'000);

    } catch (const std::exception& e) {

        std::println(stderr, "Erreur : {}", e.what());
    }

    return 0;
}
