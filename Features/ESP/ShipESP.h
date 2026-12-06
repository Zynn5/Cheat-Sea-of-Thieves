#pragma once

#include "Module.hpp"

namespace Features
{
    class ShipESP : public Xore::Module
    {
    public:
        ShipESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}