#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class NoFog : public Xore::Module
    {
    public:
        NoFog();

        bool OnStart()  override { s_NeedActiveFog = true; return true; }
        bool OnEnd()    override { s_NeedActiveFog = true; return true; }
        void OnExecute(float) override { Tick(); }
        void OnDiscard(float) override {}

        bool CanExecute() override;
        void Tick()       override;

        static void OnChange();

    private:
        inline static bool s_NeedActiveFog = false;
        inline static bool s_LastNoFog     = false;
        inline static bool s_LastSkyShaders = false;
    };
}