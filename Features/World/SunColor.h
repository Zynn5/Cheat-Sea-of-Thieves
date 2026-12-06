#pragma once

#include "Module.hpp"
#include "World.h"
#include "SavedCurveValues.h"
#include <vector>

namespace Features
{
    class SunColor : public Xore::Module
    {
    public:
        SunColor();

        void OnExecute(float deltaTime) override;
        void Bootstrap(BootstrapFlag flag) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_SavedValues = false;
        inline static bool s_NeedChange  = false;
        inline static bool s_LastState   = false;

        struct SavedSunSettings
        {
            SavedCurveValues LightSun;
            SavedCurveValues CloudSun;
            SavedCurveValues SkyDomeSun;
        };

        inline static std::vector<SavedSunSettings> Settings;
    };
}