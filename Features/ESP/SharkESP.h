#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class SharkESP : public Xore::Module
    {
    public:
        SharkESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}
