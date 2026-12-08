#pragma once

#include <stdexcept>
#include <type_traits>

namespace uin {

/// Base de toutes les erreurs métier de UIN-Campus.
class ErreurUIN : public std::runtime_error {
  public:
    using std::runtime_error::runtime_error;
};

/// Conflit avec une donnée existante.
class ConflitDonnees final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

/// Capacité maximale atteinte.
class CapaciteAtteinte final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

/// Fin de l'entrée standard pendant une saisie.
class SaisieInterrompue final : public ErreurUIN {
  public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue : fin de l'entrée"} {}
};

static_assert(std::is_nothrow_copy_constructible_v<ConflitDonnees>);
static_assert(std::is_nothrow_copy_constructible_v<SaisieInterrompue>);

} // namespace uin
