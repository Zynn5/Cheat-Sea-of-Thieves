#pragma once

#include "Module.hpp"
#include "World.h"
#include "SavedCurveValues.h"
#include <vector>

namespace Features
{
    class FogColor : public Xore::Module
    {
    public:
        FogColor();

        void OnExecute(float deltaTime) override;
        void Bootstrap(BootstrapFlag flag) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_SavedValues = false;
        inline static bool s_NeedChange  = false;
        inline static bool s_LastState   = false;

        struct SavedFogSettings
        {
            SavedCurveValues FogAway;
            SavedCurveValues FogTowards;
            SavedCurveValues FogAwayFar;
            SavedCurveValues FogUnderwater;
        };

        inline static std::vector<SavedFogSettings> Settings;
    };
}