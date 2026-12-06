#pragma once
#include "World.h"
#include "Module.hpp"

namespace Features
{
    class GrassRemoval : public Xore::Module
    {
    public:
        GrassRemoval();

        bool CanExecute() override;
        void Tick()       override;

    private:
        inline static bool s_LastState = false;
    };
}
