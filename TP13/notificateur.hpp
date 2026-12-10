#pragma once

#include <cstddef>
#include <string>
#include <string_view>

// Classe abstraite : interface commune à tous les notificateurs.
class Notificateur {
public:
    virtual ~Notificateur() = default;

    // NVI : cette méthode publique n'est pas virtuelle.
    void envoyer(std::string_view destinataire,
                 std::string_view message);

    [[nodiscard]] int nombreEnvois() const {
        return nombreEnvois_;
    }

    [[nodiscard]] virtual std::string_view canal() const = 0;

protected:
    Notificateur() = default;

private:
    [[nodiscard]] virtual bool destinataireValide(
        std::string_view destinataire) const = 0;

    virtual void transmettre(std::string_view destinataire,
                             std::string_view message) = 0;

    int nombreEnvois_{0};
};

// Capacité facultative : accusé de réception.
class AvecAccuseReception {
public:
    virtual ~AvecAccuseReception() = default;

    [[nodiscard]] virtual bool accuseRecu(
        std::string_view destinataire) const = 0;

protected:
    AvecAccuseReception() = default;
};

// Notificateur par SMS.
class NotificateurSMS final : public Notificateur {
public:
    [[nodiscard]] std::string_view canal() const override {
        return "SMS";
    }

private:
    static constexpr std::size_t longueurMax = 160;

    [[nodiscard]] bool destinataireValide(
        std::string_view numero) const override;

    void transmettre(std::string_view numero,
                     std::string_view message) override;
};

// Notificateur par courrier électronique.
class NotificateurCourriel final
    : public Notificateur,
      public AvecAccuseReception {
public:
    [[nodiscard]] std::string_view canal() const override {
        return "Courriel";
    }

    [[nodiscard]] bool accuseRecu(
        std::string_view adresse) const override;

private:
    [[nodiscard]] bool destinataireValide(
        std::string_view adresse) const override;

    void transmettre(std::string_view adresse,
                     std::string_view message) override;

    std::string dernierDestinataire_;
};
