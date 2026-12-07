
#pragma once

#include "uincampus/regles.hpp"

namespace uin {

/// Note sur 20.
/// Invariant : noteMin <= valeur() <= noteMax.
class Note {
  public:
    /// @throws std::invalid_argument si la valeur est hors de [noteMin ; noteMax]
    explicit Note(double valeur);

    /// Construit une note sur 20 à partir d'un autre barème.
    /// Exemple : 45 sur 60 donne 15 sur 20.
    /// @throws std::invalid_argument si le barème n'est pas strictement positif
    /// ou si la note obtenue est hors de [noteMin ; noteMax]
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const {
        return valeur_;
    }

    [[nodiscard]] bool estValidante() const {
        return valeur_ >= seuilValidation;
    }

    [[nodiscard]] Mention mention() const {
        return mentionPour(valeur_);
    }

  private:
    double valeur_;
};

} // namespace uin
