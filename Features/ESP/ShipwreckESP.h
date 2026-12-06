#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class ShipwreckESP : public Xore::Module
    {
    public:
        ShipwreckESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}
