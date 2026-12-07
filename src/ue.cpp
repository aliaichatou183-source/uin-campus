
#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

// Constructeur principal : il effectue les vérifications.
UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient} {
    if (code_.empty()) {
        throw std::invalid_argument("UE : le code est obligatoire");
    }

    if (intitule_.empty()) {
        throw std::invalid_argument("UE : l'intitulé est obligatoire");
    }

    if (credits_ <= 0) {
        throw std::invalid_argument("UE : les crédits doivent être positifs");
    }

    if (!(coefficient_ > 0.0)) {
        throw std::invalid_argument("UE : le coefficient doit être positif");
    }
}

// Constructeur délégant : coefficient égal aux crédits.
UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits, static_cast<double>(credits)) {}

} // namespace uin
