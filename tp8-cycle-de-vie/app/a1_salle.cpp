// A.1 : l'expérience de la section 8.12.3 (attributs construits dans l'ordre des déclarations).
#include "cycle/traceur.hpp"

namespace {

class Salle {
public:
    Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} { std::println("Salle prête"); }
    ~Salle() { std::println("Salle fermée"); }

private:
    cycle::Trace tableau_;
    cycle::Trace projecteur_;
};

} // namespace

int main()
{
    Salle s;
    std::println("cours");
}
