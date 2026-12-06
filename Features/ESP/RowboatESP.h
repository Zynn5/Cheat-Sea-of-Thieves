#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class RowboatESP : public Xore::Module
    {
    public:
        RowboatESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}
