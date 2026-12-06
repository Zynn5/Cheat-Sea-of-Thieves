#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class AutoSwap : public Xore::Module
    {
    public:
        AutoSwap();

        bool CanExecute() override;
        void Tick()       override;

        static void OnCall(FSerialisedRpc* RPC);

    private:
        inline static bool s_SwapWeapon = false;
    };
}