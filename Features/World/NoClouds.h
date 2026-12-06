#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class NoClouds : public Xore::Module
    {
    public:
        NoClouds();

        void OnExecute(float) override { Tick(); }

        bool CanExecute() override;
        void Tick()       override;

        static void OnChange();
    };
}