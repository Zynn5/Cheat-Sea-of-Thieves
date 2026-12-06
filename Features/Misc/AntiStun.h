#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class AntiStun : public Xore::Module
    {
    public:
        AntiStun();

        bool CanExecute() override;
        void Tick()       override;

        static void OnCall(FActionStateConstructionInfo* Info);

    private:
        inline static bool s_Executable = false;
        inline static bool s_Stunned    = false;
    };
}