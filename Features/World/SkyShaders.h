#pragma once

#include "Module.hpp"

namespace Features
{
    class SkyShaders : public Xore::Module
    {
    public:
        SkyShaders();

        void OnExecute(float deltaTime) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_NeedActiveSkyShaders;
        inline static bool s_LastSkyShaders;
        inline static bool s_LastNoFog;
    };
}