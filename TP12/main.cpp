
#include <iostream>
#include <optional>
#include <string>
#include <utility>

// ============================================================
// PARTIE A.1 : HERITAGE MULTIPLE SANS HERITAGE VIRTUEL
// ============================================================

class PersonneLosange {
public:
    explicit PersonneLosange(std::string nom)
        : nom_{std::move(nom)}
    {
        std::cout << "Personne(" << nom_ << ")\n";
    }

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

class EtudiantLosange : public PersonneLosange {
public:
    EtudiantLosange(std::string nom, std::string matricule)
        : PersonneLosange{std::move(nom)},
          matricule_{std::move(matricule)}
    {
        std::cout << "Etudiant(" << matricule_ << ")\n";
    }

    [[nodiscard]] const std::string& matricule() const {
        return matricule_;
    }

private:
    std::string matricule_;
};

class EmployeLosange : public PersonneLosange {
public:
    EmployeLosange(std::string nom, long long indemnite)
        : PersonneLosange{std::move(nom)},
          indemnite_{indemnite}
    {
        std::cout << "Employe(" << indemnite_ << " F)\n";
    }

    [[nodiscard]] long long indemnite() const {
        return indemnite_;
    }

private:
    long long indemnite_;
};

class MoniteurLosange : public EtudiantLosange,
                        public EmployeLosange {
public:
    MoniteurLosange(const std::string& nom,
                    std::string matricule,
                    long long indemnite,
                    std::string ue)
        : EtudiantLosange{nom, std::move(matricule)},
          EmployeLosange{nom, indemnite},
          ueEncadree_{std::move(ue)}
    {
        std::cout << "Moniteur(" << ueEncadree_ << ")\n";
    }

private:
    std::string ueEncadree_;
};

// ============================================================
// PARTIE A.3 : HERITAGE VIRTUEL
// ============================================================

class PersonneVirtuelle {
public:
    explicit PersonneVirtuelle(std::string nom)
        : nom_{std::move(nom)}
    {
        std::cout << "Personne virtuelle(" << nom_ << ")\n";
    }

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

class EtudiantVirtuel : public virtual PersonneVirtuelle {
public:
    EtudiantVirtuel(std::string nom, std::string matricule)
        : PersonneVirtuelle{nom},
          matricule_{std::move(matricule)}
    {
        std::cout << "Etudiant virtuel(" << matricule_ << ")\n";
    }

private:
    std::string matricule_;
};

class EmployeVirtuel : public virtual PersonneVirtuelle {
public:
    EmployeVirtuel(std::string nom, long long indemnite)
        : PersonneVirtuelle{nom},
          indemnite_{indemnite}
    {
        std::cout << "Employe virtuel(" << indemnite_ << " F)\n";
    }

private:
    long long indemnite_;
};

class MoniteurVirtuel : public EtudiantVirtuel,
                        public EmployeVirtuel {
public:
    MoniteurVirtuel(const std::string& nom,
                    std::string matricule,
                    long long indemnite,
                    std::string ue)
        : PersonneVirtuelle{nom},
          EtudiantVirtuel{nom, std::move(matricule)},
          EmployeVirtuel{nom, indemnite},
          ueEncadree_{std::move(ue)}
    {
        std::cout << "Moniteur virtuel(" << ueEncadree_ << ")\n";
    }

private:
    std::string ueEncadree_;
};

// ============================================================
// PARTIE B : COMPOSITION AVEC OPTIONAL
// ============================================================

class PersonneComposition {
public:
    explicit PersonneComposition(std::string nom)
        : nom_{std::move(nom)}
    {
    }

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class EtudiantComposition : public PersonneComposition {
public:
    EtudiantComposition(std::string nom, std::string matricule)
        : PersonneComposition{std::move(nom)},
          matricule_{std::move(matricule)}
    {
    }

    void signerContrat(ContratMonitorat contrat) {
        monitorat_ = std::move(contrat);
    }

    void terminerContrat() {
        monitorat_.reset();
    }

    [[nodiscard]] bool estMoniteur() const {
        return monitorat_.has_value();
    }

    [[nodiscard]] const std::optional<ContratMonitorat>&
    monitorat() const {
        return monitorat_;
    }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

// ============================================================
// PROGRAMME PRINCIPAL
// ============================================================

int main() {
    std::cout << "\n========== PARTIE A.1 : LOSANGE ==========\n";

    MoniteurLosange m1{
        "Garba", "UIN-2026-042", 45000, "INF201"
    };

    std::cout << "Taille Moniteur sans heritage virtuel : "
              << sizeof(MoniteurLosange) << " octets\n";

    // Cette instruction est volontairement commentee :
    // std::cout << m1.nom();
    //
    // Elle provoque une ambiguite car MoniteurLosange
    // contient deux PersonneLosange.

    std::cout << "\n========== PARTIE A.3 : HERITAGE VIRTUEL ==========\n";

    MoniteurVirtuel m2{
        "Garba", "UIN-2026-042", 45000, "INF201"
    };

    std::cout << "Nom du moniteur : " << m2.nom() << '\n';

    std::cout << "Taille Moniteur avec heritage virtuel : "
              << sizeof(MoniteurVirtuel) << " octets\n";

    std::cout << "\n========== PARTIE B : COMPOSITION ==========\n";

    EtudiantComposition e{
        "Garba", "UIN-2026-042"
    };

    std::cout << "Etudiant : " << e.nom() << '\n';
    std::cout << "Est moniteur ? "
              << (e.estMoniteur() ? "Oui" : "Non") << '\n';

    std::cout << "\n--- Signature du contrat ---\n";

    e.signerContrat({
        .indemnite = 45000,
        .ueEncadree = "INF201"
    });

    if (e.estMoniteur()) {
        std::cout << e.nom()
                  << " encadre "
                  << e.monitorat()->ueEncadree
                  << " pour "
                  << e.monitorat()->indemnite
                  << " F\n";
    }

    std::cout << "\n--- Fin du contrat ---\n";

    e.terminerContrat();

    std::cout << "Est moniteur ? "
              << (e.estMoniteur() ? "Oui" : "Non") << '\n';

    return 0;
}
