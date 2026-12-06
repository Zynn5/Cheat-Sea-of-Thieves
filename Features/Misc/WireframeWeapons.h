#pragma once

#include "Module.hpp"

namespace Features
{
    class WireframeWeapons : public Xore::Module
    {
    public:
        WireframeWeapons();

        bool CanExecute() override;
        void Tick()       override;
    };
}