#include "WeaponsSensRemoval.h"
#include "Includes.h"

namespace Features
{
    WeaponsSensRemoval::WeaponsSensRemoval(): Xore::Module("WeaponsSensRemoval") {}

    bool WeaponsSensRemoval::CanExecute()
    {
        return IsPlaying() && cfg.Misc.WeaponsSensRemoval && WeaponReady() && (isSniper() || isPistol() || isBlunder());
    }

    void WeaponsSensRemoval::Tick()
    {
        if (isSniper())
        {
            if (SavedSniper != Cache::Weapon)
            {
                SavedSniper = Cache::Weapon;

                if (Cache::Weapon->AimSensitivityComponent)
                {
                    Cache::Weapon->AimSensitivityComponent->K2_DestroyComponent(Cache::Weapon->AimSensitivityComponent);
                    Cache::Weapon->AimSensitivityComponent = nullptr;
                }
            }
        }
        else if (isPistol())
        {
            if (SavedPistol != Cache::Weapon)
            {
                SavedPistol = Cache::Weapon;

                if (Cache::Weapon->AimSensitivityComponent)
                {
                    Cache::Weapon->AimSensitivityComponent->K2_DestroyComponent(Cache::Weapon->AimSensitivityComponent);
                    Cache::Weapon->AimSensitivityComponent = nullptr;
                }
            }
        }
        else if (isBlunder())
        {
            if (SavedBlunder != Cache::Weapon)
            {
                SavedBlunder = Cache::Weapon;

                if (Cache::Weapon->AimSensitivityComponent)
                {
                    Cache::Weapon->AimSensitivityComponent->K2_DestroyComponent(Cache::Weapon->AimSensitivityComponent);
                    Cache::Weapon->AimSensitivityComponent = nullptr;
                }
            }
        }
    }
}