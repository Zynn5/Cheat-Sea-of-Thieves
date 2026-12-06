#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class WeaponsSensRemoval : public Xore::Module
    {
    public:
        WeaponsSensRemoval();

        bool CanExecute() override;
        void Tick()       override;

    private:
        inline static AProjectileWeapon* SavedSniper  = nullptr;
        inline static AProjectileWeapon* SavedPistol  = nullptr;
        inline static AProjectileWeapon* SavedBlunder = nullptr;
    };
}