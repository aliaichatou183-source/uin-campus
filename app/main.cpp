
#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>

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

    return uin::UE{uin::lireTexteNonVide(" Code : "), uin::lireTexteNonVide(" Intitulé : "),
                   uin::lireEntier(" Crédits (1 à 30) : ", 1, 30),
                   static_cast<double>(uin::lireEntier(" Coefficient (1 à 10) : ", 1, 10))};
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
        std::println("UIN-Campus {} — Relevé d'un étudiant\n", uin::version());

        const std::string matricule = uin::lireTexteNonVide("Matricule : ");

        const std::string nom = uin::lireTexteNonVide("Nom : ");

        const std::string prenom = uin::lireTexteNonVide("Prénom : ");

        uin::Etudiant etudiant{matricule, nom, prenom};

        const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);

        for (int i{1}; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);

            const uin::Note note{uin::lireNote(" Note : ")};

            etudiant.enregistrerResultat(ue, note);
        }

        afficherReleve(etudiant);

    } catch (const std::exception &e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
