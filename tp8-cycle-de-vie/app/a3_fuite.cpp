// A.3 : new sans delete -> la destruction n'a jamais lieu, LeakSanitizer signale la fuite.
#include "cycle/traceur.hpp"

int main()
{
    auto* p = new cycle::Traceur{"dynamique"};
    (void)p;
    std::println("fin de main (le delete est oublié)");
}
