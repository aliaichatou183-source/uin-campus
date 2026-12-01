
#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// Type d'opération effectué sur la carte.
enum class TypeOperation {
    Recharge,
    Paiement
};

// Représente une opération dans l'historique.
struct Operation {
    TypeOperation type;
    std::int64_t montant;
    std::string libelle;
    std::int64_t soldeApres;
};

class CarteCampus {
public:
    // Constructeur
    CarteCampus(std::string numero, std::string matricule);

    // Méthodes de consultation
    [[nodiscard]] const std::string& numero() const;
    [[nodiscard]] const std::string& matricule() const;
    [[nodiscard]] std::int64_t solde() const;
    [[nodiscard]] bool estBloquee() const;

    [[nodiscard]] const std::vector<Operation>& historique() const;

    // Opérations financières
    void recharger(std::int64_t montant);

    [[nodiscard]] bool payer(
        std::int64_t montant,
        std::string_view libelle
    );

    // Gestion du blocage
    void bloquer();
    void debloquer();

private:
    // Vérification interne
    void verifierOperationPossible(std::int64_t montant) const;

    // Attributs privés
    std::string numero_;
    std::string matricule_;

    std::int64_t solde_{0};

    bool bloquee_{false};

    std::vector<Operation> historique_;
};
