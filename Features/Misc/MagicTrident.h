#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class MagicTrident : public Xore::Module
    {
    public:
        MagicTrident();

        bool CanExecute() override;
        void Tick()       override;

        static void OnCall(FSerialisedRpc* RPC);

    private:
        inline static bool s_Executable = false;
        inline static bool s_HasTarget = false;
        inline static FVector s_TargetLocation{};
    };
}
