
#pragma once

#include <string>
#include <string_view>

namespace uin {

/// État civil d'une personne.
struct EtatCivil {
    std::string nom;
    std::string prenom;
};

/// Classe de base représentant une personne.
class Personne {
  public:
    [[nodiscard]] const std::string &nom() const {
        return etatCivil_.nom;
    }

    [[nodiscard]] const std::string &prenom() const {
        return etatCivil_.prenom;
    }

    [[nodiscard]] std::string nomComplet() const;

  protected:
    explicit Personne(EtatCivil etatCivil);

    // Les opérations de copie et de déplacement sont réservées
    // aux classes dérivées.
    Personne(const Personne &) = default;
    Personne(Personne &&) noexcept = default;

    Personne &operator=(const Personne &) = default;
    Personne &operator=(Personne &&) noexcept = default;

    // Destructeur protégé : Personne n'est pas destinée à être
    // détruite directement à travers une référence de base.
    ~Personne() = default;

    static void verifierNonVide(std::string_view valeur, std::string_view description);

  private:
    EtatCivil etatCivil_;
};

} // namespace uin
