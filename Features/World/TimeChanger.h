#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class TimeChanger : public Xore::Module
    {
    public:
        TimeChanger();

        void OnExecute(float) override { Tick(); }

        bool CanExecute() override;
        void Tick()       override;
    };
}