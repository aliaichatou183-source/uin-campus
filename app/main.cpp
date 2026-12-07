
#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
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

void afficherReleve(const uin::Etudiant &etudiant) {
    std::println("\n{:=<72}", "");
    std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");

    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef", "Crédits", "Note",
                 "Statut");

    std::println("{:-<72}", "");

    for (const auto &[ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(), ue.intitule(),
                     ue.coefficient(), ue.credits(), note.valeur(),
                     note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:-<72}", "");

    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f}", uin::arrondir(etudiant.moyenne()));

        std::println("Crédits : {} / {}", etudiant.creditsObtenus(), etudiant.creditsInscrits());

        std::println("Mention : {}", uin::libelle(etudiant.mention()));
    }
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

void afficherClassement(const uin::Promotion &promotion) {
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");

    int rang{1};

    for (const uin::Etudiant *e : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang++, e->nomComplet(),
                     uin::arrondir(e->moyenne()), uin::libelle(e->mention()));
    }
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

        // 1. Saisie des UE une seule fois.
        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);

        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));

        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        // 2. Saisie des étudiants et de leurs notes.
        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);

        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);

            uin::Etudiant etudiant{{.matricule = uin::lireTexteNonVide(" Matricule : "),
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

        // 3. Affichage des relevés et du classement.
        for (const uin::Etudiant &e : promotion.etudiants()) {
            afficherReleve(e);
        }

        afficherClassement(promotion);

    } catch (const std::exception &e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
