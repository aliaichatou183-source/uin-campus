
#include "carte_campus.hpp"

#include <stdexcept>
#include <utility>

// Constructeur
CarteCampus::CarteCampus(
    std::string numero,
    std::string matricule
)
    : numero_{std::move(numero)},
      matricule_{std::move(matricule)}
{
    if (numero_.empty() || matricule_.empty()) {
        throw std::invalid_argument(
            "CarteCampus : numero et matricule obligatoires"
        );
    }
}

// Méthodes de consultation
const std::string& CarteCampus::numero() const
{
    return numero_;
}

const std::string& CarteCampus::matricule() const
{
    return matricule_;
}

std::int64_t CarteCampus::solde() const
{
    return solde_;
}

bool CarteCampus::estBloquee() const
{
    return bloquee_;
}

const std::vector<Operation>& CarteCampus::historique() const
{
    return historique_;
}

// Vérification des opérations
void CarteCampus::verifierOperationPossible(
    std::int64_t montant
) const
{
    if (montant <= 0) {
        throw std::invalid_argument(
            "Le montant doit etre strictement positif"
        );
    }

    if (bloquee_) {
        throw std::logic_error(
            "La carte est bloquee"
        );
    }
}

// Recharger la carte
void CarteCampus::recharger(std::int64_t montant)
{
    verifierOperationPossible(montant);

    solde_ += montant;

    historique_.push_back({
        TypeOperation::Recharge,
        montant,
        "Recharge",
        solde_
    });
}

// Effectuer un paiement
bool CarteCampus::payer(
    std::int64_t montant,
    std::string_view libelle
)
{
    verifierOperationPossible(montant);

    if (montant > solde_) {
        return false;
    }

    solde_ -= montant;

    historique_.push_back({
        TypeOperation::Paiement,
        montant,
        std::string{libelle},
        solde_
    });

    return true;
}

// Bloquer la carte
void CarteCampus::bloquer()
{
    bloquee_ = true;
}

// Débloquer la carte
void CarteCampus::debloquer()
{
    bloquee_ = false;
}
