#include "notificateur.hpp"

#include <iostream>
#include <stdexcept>

// ============================================================
// NOTIFICATEUR : METHODE NVI
// ============================================================

void Notificateur::envoyer(
    std::string_view destinataire,
    std::string_view message)
{
    if (message.empty()) {
        throw std::invalid_argument("Message vide");
    }

    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument(
            "Destinataire invalide pour " +
            std::string{canal()} + " : " +
            std::string{destinataire});
    }

    transmettre(destinataire, message);

    // On compte uniquement les transmissions réussies.
    ++nombreEnvois_;
}

// ============================================================
// NOTIFICATEUR SMS
// ============================================================

bool NotificateurSMS::destinataireValide(
    std::string_view numero) const
{
    constexpr std::string_view indicatif = "+227";

    if (numero.size() != indicatif.size() + 8) {
        return false;
    }

    if (!numero.starts_with(indicatif)) {
        return false;
    }

    for (char caractere : numero.substr(indicatif.size())) {
        if (caractere < '0' || caractere > '9') {
            return false;
        }
    }

    return true;
}

void NotificateurSMS::transmettre(
    std::string_view numero,
    std::string_view message)
{
    std::cout << "[SMS -> " << numero << "] "
              << message.substr(0, longueurMax) << '\n';
}

// ============================================================
// NOTIFICATEUR COURRIEL
// ============================================================

bool NotificateurCourriel::destinataireValide(
    std::string_view adresse) const
{
    const auto arobase = adresse.find('@');

    if (arobase == std::string_view::npos || arobase == 0) {
        return false;
    }

    const auto point = adresse.find('.', arobase + 1);

    return point != std::string_view::npos
        && point > arobase + 1
        && point + 1 < adresse.size();
}

void NotificateurCourriel::transmettre(
    std::string_view adresse,
    std::string_view message)
{
    std::cout << "[Courriel -> " << adresse << "] "
              << message << '\n';

    dernierDestinataire_ = adresse;
}

bool NotificateurCourriel::accuseRecu(
    std::string_view adresse) const
{
    // Simulation : seul le dernier destinataire est mémorisé.
    return adresse == dernierDestinataire_;
}
