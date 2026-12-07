#pragma once

#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
#include <vector>

namespace uin {

/// Identité civile et universitaire d'un étudiant.
struct Identite {
    Matricule matricule;
    std::string nom;
    std::string prenom;
};

/// Note obtenue par un étudiant dans une UE.
struct ResultatUE {
    UE ue;
    Note note;
};

/// Étudiant inscrit à l'UIN.
class Etudiant : public Personne {
public:
    explicit Etudiant(Identite identite);

    Etudiant(Identite identite,
             std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] const Matricule &matricule() const {
        return matricule_;
    }

    void enregistrerResultat(UE ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE> &resultats() const {
        return resultats_;
    }

    [[nodiscard]] bool aDesResultats() const {
        return !resultats_.empty();
    }

    /// @pre aDesResultats()
    [[nodiscard]] double moyenne() const;

    [[nodiscard]] int creditsObtenus() const;

    [[nodiscard]] int creditsInscrits() const;

    /// @pre aDesResultats()
    [[nodiscard]] Mention mention() const;

    /// Résultat dont la note est la plus haute.
    /// En cas d'égalité, renvoie le premier résultat rencontré.
    /// @pre aDesResultats()
    [[nodiscard]] const ResultatUE &meilleurResultat() const;

private:
    Matricule matricule_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
