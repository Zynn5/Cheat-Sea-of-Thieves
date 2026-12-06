#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class LegitBot : public Xore::Module
    {
    public:
        LegitBot();

        void OnExecute(float deltaTime) override;
        void OnDiscard(float deltaTime) override;

        bool CanExecute() override;
        void Tick() override;

        static bool isAiming();
    };
}