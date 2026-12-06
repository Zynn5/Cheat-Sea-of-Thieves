#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class WireframeWater : public Xore::Module
    {
    public:
        WireframeWater();

        bool OnStart()  override { s_NeedActiveWater = true; return true; }
        bool OnEnd()    override { s_NeedActiveWater = true; return true; }
        void OnExecute(float) override { Tick(); }

        bool CanExecute() override;
        void Tick()       override;

        static void OnChange();

    private:
        inline static bool s_NeedActiveWater = false;
    };
}