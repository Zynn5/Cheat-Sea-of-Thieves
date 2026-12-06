#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class PerfMode : public Xore::Module
    {
    public:
        PerfMode();

        void OnExecute(float) override { Tick(); }

        bool CanExecute() override;
        void Tick()       override;

        static void OnChange();

    private:
        inline static bool s_LastState = false;
    };
}