#include "AutoAmmo.h"
#include "Includes.h"

namespace Features
{
    AutoAmmo::AutoAmmo(): Xore::Module("AutoAmmo") {}

    bool AutoAmmo::CanExecute()
    {
        return IsPlaying() && cfg.Misc.autoAmmo && Xore::Probe::Alive(Cache::Pawn) && AmmoNearby() && 
            WeaponReady() && isDefaultWeapon() && Cache::Weapon->IsA(AProjectileWeapon::StaticClass()) && Cache::Weapon->AmmoLeft < Cache::Weapon->WeaponParameters.AmmoClipSize;
    }

    void AutoAmmo::Tick()
    {
        auto now = GetTickCount64();

        if (now - LastInteractionCheck < 250)
            return;

        for (auto box : Cache::AmmoBoxes)
        {
            if (box->IsA(AAmmoChest::StaticClass()))
            {
                if (!Cache::Pawn->IsInteractionValid(box, 0))
                    continue;

                Cache::Weapon->AmmoLeft = Cache::Weapon->WeaponParameters.AmmoClipSize;
                Cache::Weapon->OnRep_AmmoLeft(0);

                Cache::Pawn->Interact(box);

                Cache::Weapon->AmmoLeft = Cache::Weapon->WeaponParameters.AmmoClipSize;
                Cache::Weapon->OnRep_AmmoLeft(0);

                break;
            }
        }

        LastInteractionCheck = now;
    }
}
