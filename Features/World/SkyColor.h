#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class SkyColor : public Xore::Module
    {
    public:
        SkyColor();

        void OnExecute(float deltaTime) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_NeedChange = false;
    };
}