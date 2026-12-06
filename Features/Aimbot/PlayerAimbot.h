#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class PlayerAimbot : public Xore::Module
    {
    public:
        PlayerAimbot();

        void OnExecute(float deltaTime) override;

        bool CanExecute() override;
        void Tick() override;

        static bool isAiming();
        static void DrawFovCircle();
        static void OnCall(FSerialisedRpc* RPC);
        static void OnBuildFireCall(AProjectileWeapon* Weapon, FFireRequest* OutRequest, AActor* Instigator, FProjectileAim* ProjectileAim);
        static AActor* GetBestTarget();
        static FVector GetSocketLocation(AActor* player);

    private:
        enum class CharacterTarget
        {
            Head,
            Spine,
            Hips,
            Legs
        };

        inline static FVector targetLoc;
        inline static AActor* silentTarget;
        inline static FVector silentLoc;
        inline static bool    isVisable;

        inline static bool     s_camRotPatched  = false;
        inline static FRotator s_savedCamRot    = {};
    };
}