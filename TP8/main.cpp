
#include <iostream>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// TRACE : observer la construction, la copie et la destruction
// ============================================================

struct Trace {
    explicit Trace(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+ construction de {}", nom_);
    }

    Trace(const Trace& autre)
        : nom_{autre.nom_}
    {
        std::println("copie de {}", nom_);
    }

    ~Trace()
    {
        std::println("- destruction de {}", nom_);
    }

    std::string nom_;
};

// ============================================================
// SALLE : attributs construits avant le corps du constructeur
// ============================================================

class Salle {
public:
    Salle()
        : tableau_{"tableau"}, projecteur_{"projecteur"}
    {
        std::println("Salle prête");
    }

    ~Salle()
    {
        std::println("Salle fermée");
    }

private:
    Trace tableau_;
    Trace projecteur_;
};

// ============================================================
// FRAGILE : construction pouvant échouer
// ============================================================

class Fragile {
public:
    explicit Fragile(bool echouer)
        : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }

    ~Fragile()
    {
        std::println("corps du destructeur de Fragile");
    }

private:
    Trace premier_;
    Trace second_;
};

// ============================================================
// PARTIE A.1 : expérience de la Salle
// ============================================================

void partieA1()
{
    std::println("\n===== A.1 : EXPERIENCE DE LA SALLE =====");

    Salle s;
    std::println("cours");
}

// ============================================================
// PARTIE A.2 : références
// ============================================================

void partieA2()
{
    std::println("\n===== A.2 : REFERENCE CONSTANTE =====");

    const Trace& ref = Trace{"prolongé"};

    std::println("La référence existe encore.");

    // Pour vérifier l'erreur de compilation, remplacer
    // const Trace& par Trace& dans la ligne précédente.
    (void)ref;
}

// ============================================================
// PARTIE A.3 : allocation dynamique sans delete
// ============================================================

void partieA3()
{
    std::println("\n===== A.3 : NEW SANS DELETE =====");

    Trace* p = new Trace{"dynamique"};

    // Fuite volontaire pour cette expérience.
    // Ne pas ajouter delete ici.
    (void)p;
}

// ============================================================
// PARTIE A.4 : allocation avec unique_ptr
// ============================================================

void partieA4()
{
    std::println("\n===== A.4 : MAKE_UNIQUE =====");

    auto p = std::make_unique<Trace>("dynamique");

    std::println("Fin du bloc");
}

// ============================================================
// PARTIE B.1 : échec pendant la construction
// ============================================================

void partieB1()
{
    std::println("\n===== B.1 : CONSTRUCTION AVEC ECHEC =====");

    try {
        Fragile f{true};
    }
    catch (const std::exception& e) {
        std::println("exception : {}", e.what());
    }
}

// ============================================================
// PARTIE B.2 : construction réussie
// ============================================================

void partieB2()
{
    std::println("\n===== B.2 : CONSTRUCTION REUSSIE =====");

    {
        Fragile f{false};
    }

    std::println("Fin du bloc de Fragile.");
}

// ============================================================
// PARTIE C.1 : push_back sans reserve
// ============================================================

void variante1()
{
    std::println("\n===== C.1 : PUSH_BACK SANS RESERVE =====");

    std::vector<Trace> v;

    v.push_back(Trace{"A"});
    v.push_back(Trace{"B"});
    v.push_back(Trace{"C"});
}

// ============================================================
// PARTIE C.2 : push_back avec reserve
// ============================================================

void variante2()
{
    std::println("\n===== C.2 : PUSH_BACK AVEC RESERVE =====");

    std::vector<Trace> v;
    v.reserve(3);

    v.push_back(Trace{"A"});
    v.push_back(Trace{"B"});
    v.push_back(Trace{"C"});
}

// ============================================================
// PARTIE C.3 : emplace_back sans reserve
// ============================================================

void variante3()
{
    std::println("\n===== C.3 : EMPLACE_BACK SANS RESERVE =====");

    std::vector<Trace> v;

    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

// ============================================================
// PARTIE C.4 : emplace_back avec reserve
// ============================================================

void variante4()
{
    std::println("\n===== C.4 : EMPLACE_BACK AVEC RESERVE =====");

    std::vector<Trace> v;
    v.reserve(3);

    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
}

// ============================================================
// MENU PRINCIPAL
// ============================================================

int main()
{
    int choix{};

    std::println("====================================");
    std::println(" TP8 - OBSERVER LE CYCLE DE VIE");
    std::println("====================================");
    std::println("1. Partie A.1 - Salle");
    std::println("2. Partie A.2 - References");
    std::println("3. Partie A.3 - new sans delete");
    std::println("4. Partie A.4 - make_unique");
    std::println("5. Partie B.1 - Construction avec echec");
    std::println("6. Partie B.2 - Construction reussie");
    std::println("7. Variante 1 - push_back sans reserve");
    std::println("8. Variante 2 - push_back avec reserve");
    std::println("9. Variante 3 - emplace_back sans reserve");
    std::println("10. Variante 4 - emplace_back avec reserve");
    std::println("0. Quitter");
    std::print("\nVotre choix : ");

    if (!(std::cin >> choix)) {
        std::println("Choix invalide.");
        return 1;
    }

    switch (choix) {
        case 1: partieA1(); break;
        case 2: partieA2(); break;
        case 3: partieA3(); break;
        case 4: partieA4(); break;
        case 5: partieB1(); break;
        case 6: partieB2(); break;
        case 7: variante1(); break;
        case 8: variante2(); break;
        case 9: variante3(); break;
        case 10: variante4(); break;
        case 0:
            std::println("Fin du programme.");
            break;
        default:
            std::println("Choix invalide.");
            return 1;
    }

    return 0;
}
