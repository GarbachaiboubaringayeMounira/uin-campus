// A.4 : std::make_unique -> la destruction est automatique, à la fin du bloc qui contient p.
#include "cycle/traceur.hpp"

#include <memory>

int main()
{
    {
        auto p = std::make_unique<cycle::Traceur>("dynamique");
        std::println("dans le bloc");
    }
    std::println("après le bloc");
}
