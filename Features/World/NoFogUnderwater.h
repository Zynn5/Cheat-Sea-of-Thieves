#pragma once

#include "Module.hpp"
#include <vector>

namespace Features
{
    class NoFogUnderwater : public Xore::Module
    {
    public:
        NoFogUnderwater();

        void OnExecute(float deltaTime) override;
        void Bootstrap(BootstrapFlag flag) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_SavedValues        = false;
        inline static bool s_LastNoFogUnderwater = false;

        struct SavedLightingSettings
        {
            float FogUnderwaterMaxOpacityStatic;
            float FogUnderwaterScatterExpStatic;
        };

        inline static std::vector<SavedLightingSettings> Settings;
    };
}