#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class Weapon : public Xore::Module
    {
    public:
        Weapon();

        void OnExecute(float deltaTime) override;
        void OnDiscard(float deltaTime) override;

        bool CanExecute() override;
        void Tick() override;

        static void OnCall(FSerialisedRpc* RPC);

    private:
        inline static bool s_DidShot = false;
        inline static bool s_CanDraw = false;
    };
}