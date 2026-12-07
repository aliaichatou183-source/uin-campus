
#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::println("Usage : uin-campus [--version] [--aide]");
    std::println("  --version  affiche la version et les informations de construction");
    std::println("  --aide     affiche cette aide");
}

[[nodiscard]] uin::EtatCivil saisirEtatCivil() {
    return uin::EtatCivil{.nom = uin::lireTexteNonVide(" Nom : "),
                          .prenom = uin::lireTexteNonVide(" Prénom : ")};
}

[[nodiscard]] uin::Grade saisirGrade() {
    std::println("\nGrades disponibles :");
    std::println("  1. Assistant");
    std::println("  2. Maître-assistant");
    std::println("  3. Maître de conférences");
    std::println("  4. Professeur titulaire");

    const int choix = uin::lireEntier(" Grade (1 à 4) : ", 1, 4);

    return static_cast<uin::Grade>(choix - 1);
}

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
    std::println("{} {}", role, personne.nomComplet());
}

Suite traiterOptions(std::span<char *> arguments) {
    if (arguments.size() <= 1) {
        return Suite::Continuer;
    }

    for (char *argument : arguments.subspan(1)) {
        const std::string_view option{argument};

        if (option == "--version") {
            std::println("{}", uin::informationsConstruction());
            return Suite::Terminer;
        }

        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }

        std::println(stderr, "Option inconnue : {}", option);
        afficherAide();
        return Suite::Erreur;
    }

    return Suite::Continuer;
}

void afficherReleve(const uin::Etudiant &etudiant, const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
    std::println("\n{:=<72}", "");
    std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");

    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef", "Crédits", "Note",
                 "Statut");

    std::println("{:-<72}", "");

    for (const auto &[ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(), ue.intitule(),
                     ue.coefficient(), ue.credits(), note,
                     note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:-<72}", "");

    if (etudiant.aDesResultats()) {
        const auto &meilleur = etudiant.meilleurResultat();

        std::println("Moyenne : {:.2f}    Crédits : {} / {}", uin::arrondir(etudiant.moyenne()),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits());

        std::println("Mention : {}", etudiant.mention());

        std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue.code(), meilleur.note);
    }

    std::println();
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);
}

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);

    std::string code = uin::lireTexteNonVide(" Code : ");

    std::string intitule = uin::lireTexteNonVide(" Intitulé : ");

    const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);

    const int coefficient =
        uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

    if (coefficient == 0) {
        return uin::UE{std::move(code), std::move(intitule), credits};
    }

    return uin::UE{std::move(code), std::move(intitule), credits, static_cast<double>(coefficient)};
}

// Saisie manuelle ou attribution automatique du matricule.
[[nodiscard]] uin::Matricule saisirMatricule(uin::Matricule::Generateur &generateur) {
    while (true) {
        std::print(" Matricule (Entrée = attribution automatique) : ");

        std::string saisie;

        if (!std::getline(std::cin, saisie)) {
            throw std::runtime_error("Impossible de lire le matricule.");
        }

        // Entrée seule : attribution automatique.
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();

            std::println(" → matricule attribué : {}", attribue);
            return attribue;
        }

        // Saisie manuelle : vérifier le format avant construction.
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }

        std::println(" Format attendu : {}-AAAA-NNN (ex. {}-2026-001)", uin::Matricule::prefixe,
                     uin::Matricule::prefixe);
    }
}

void afficherClassement(const uin::Promotion &promotion, const uin::Enseignant &responsable) {
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");

    for (const auto &[rang, etudiant] : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang, etudiant->nomComplet(),
                     uin::arrondir(etudiant->moyenne()), etudiant->mention());
    }

    std::println();
    std::println("Responsable pédagogique : {}", responsable.nomComplet());
    std::println("Grade : {}", responsable.grade());
}

} // namespace

int main(int argc, char *argv[]) {
    const std::span arguments{argv, static_cast<std::size_t>(argc)};

    switch (traiterOptions(arguments)) {
    case Suite::Terminer:
        return EXIT_SUCCESS;

    case Suite::Erreur:
        return EXIT_FAILURE;

    case Suite::Continuer:
        break;
    }

    try {
        std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());

        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

        // Responsable pédagogique.
        std::println("\n--- Responsable pédagogique ---");

        uin::Enseignant responsable{saisirEtatCivil(), saisirGrade(),
                                    uin::lireTexteNonVide(" Spécialité : ")};

        // Agent de scolarité.
        std::println("\n--- Agent de scolarité ---");

        uin::Administratif agent{saisirEtatCivil(), "Scolarité",
                                 uin::lireTexteNonVide(" Fonction : ")};

        // 1. Saisie des UE une seule fois.
        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);

        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));

        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        // 2. Nombre d'étudiants.
        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);

        // 3. Création du générateur pour l'année choisie.
        const int annee = uin::lireEntier("Année d'inscription (2000 à 2100) : ", 2000, 2100);

        uin::Matricule::Generateur generateur{annee};

        // 4. Saisie des étudiants et de leurs notes.
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);

            uin::Etudiant etudiant{{.matricule = saisirMatricule(generateur),
                                    .nom = uin::lireTexteNonVide(" Nom : "),
                                    .prenom = uin::lireTexteNonVide(" Prénom : ")}};

            for (const uin::UE &ue : ues) {
                const double note = uin::lireNote(std::format("\n Note en {} : ", ue.code()));

                etudiant.enregistrerResultat(ue, uin::Note{note});
            }

            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument &e) {
                std::println(stderr, " {} — étudiant ignoré", e.what());
            }
        }

        // 5. Affichage des relevés.
        for (const uin::Etudiant &e : promotion.etudiants()) {
            afficherReleve(e, responsable, agent);
        }
        // 6. Affichage du classement avec gestion des ex æquo.
        afficherClassement(promotion, responsable);
    } catch (const std::exception &e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
