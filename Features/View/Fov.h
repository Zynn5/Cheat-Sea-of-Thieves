#pragma once

#include "World.h"
#include "Objects.h"
#include "Module.hpp"

namespace Features
{
    struct FFOVHandler
    {
        char pad_00[0x34];      // 0x00 - 0x34
        float DefaultFOV;       // 0x34
        char pad_38[0x0C];      // 0x38 - 0x44
        float TargetFOV;        // 0x44
        float Scale;            // 0x48
        float Correction;       // 0x4C
        uint8_t bHasTargetFOV;  // 0x50 

        inline void SetFOV(float fov)
        {
            TargetFOV = fov;
            DefaultFOV = fov;
            bHasTargetFOV = 1;
        }

        inline void SetTargetFOVOnly(float fov)
        {
            TargetFOV = fov;
            bHasTargetFOV = 1;
        }

        inline static float CalculateScaledFOV(float desiredFov, float baseFovSetting = 120.0f)
        {
            if (baseFovSetting <= 0.0f) baseFovSetting = 120.0f;
            return (desiredFov / baseFovSetting) * 78.0f;
        }
    };

    class Fov : public Xore::Module
    {
    public:
        Fov();

        void OnExecute(float deltaTime) override;

        bool CanExecute() override;
        void Tick() override;

        static void OnChange();
        static void OnCall(void* FOVHandler, float& TargetFOV);

        static void DirectSetFOV(float fov);

    private:
        inline static bool onCannon = false;
        inline static bool onWheel = false;
        inline static bool onMap = false;
        inline static bool onSail = false;
        inline static bool onLadder = false;
        inline static bool onAnchor = false;

        inline static float SavedSprintFov = 0.f;
        inline static float SavedBlunderFov = 0.f;
        inline static float SavedPistolFov = 0.f;
        inline static float SavedSniperFov = 0.f;
    };
}