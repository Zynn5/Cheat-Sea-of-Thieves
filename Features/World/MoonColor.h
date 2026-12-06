#pragma once

#include "Module.hpp"
#include "World.h"
#include "SavedCurveValues.h"
#include <vector>

namespace Features
{
    class MoonColor : public Xore::Module
    {
    public:
        MoonColor();

        void OnExecute(float deltaTime) override;
        void Bootstrap(BootstrapFlag flag) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_SavedValues = false;
        inline static bool s_NeedChange = false;
        inline static bool s_LastState = false;

        struct SavedMoonSettings
        {
            SavedCurveValues SkyDomeMoon;
            SavedCurveValues SkyLight;
        };

        inline static std::vector<SavedMoonSettings> Settings;
    };
}
