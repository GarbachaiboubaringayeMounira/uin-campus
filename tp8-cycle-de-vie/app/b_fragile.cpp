// B : exception pendant la construction.
// Cible b_fragile_echec : Fragile f{true}.   Cible b_fragile_ok : Fragile f{false}.
#include "cycle/traceur.hpp"

#include <exception>
#include <stdexcept>

#ifndef ECHOUER
#define ECHOUER true
#endif

namespace {

class Fragile {
public:
    explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }
    ~Fragile() { std::println("  corps du destructeur de Fragile"); }

private:
    cycle::Traceur premier_;
    cycle::Traceur second_;
};

} // namespace

int main()
{
    try {
        Fragile f{ECHOUER};
    } catch (const std::exception& e) {
        std::println("exception : {}", e.what());
    }
}
