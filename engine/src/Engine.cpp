#include "Quanta/Engine.h"

#include <iostream>

namespace Quanta
{
    std::string_view Version()
    {
        return QUANTA_VERSION;
    }

    void SayHello()
    {
        std::cout << "Quanta engine v" << Version() << " says hello!\n";
    }
}
