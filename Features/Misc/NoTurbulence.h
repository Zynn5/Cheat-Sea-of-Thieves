#pragma once
#include "Module.hpp"
#include "World.h"

namespace Features
{
    class NoTurbulence : public Xore::Module
    {
    public:
        NoTurbulence();
        bool CanExecute() override;
        void Tick() override;

        static constexpr float kDefaultDrift = 600.f;
    };
}
