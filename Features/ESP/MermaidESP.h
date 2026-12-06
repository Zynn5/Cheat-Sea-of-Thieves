#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class MermaidESP : public Xore::Module
    {
    public:
        MermaidESP();

        bool CanExecute() override;
        void Tick()       override;
    };
}
