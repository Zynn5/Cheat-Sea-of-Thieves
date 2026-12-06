#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class SirenESP : public Xore::Module
    {
    public:
        SirenESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}
