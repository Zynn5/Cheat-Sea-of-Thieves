#include "WireframeWeapons.h"
#include "Includes.h"

namespace Features
{
    WireframeWeapons::WireframeWeapons(): Xore::Module("WireframeWeapons") {}

    bool WireframeWeapons::CanExecute()
    {
        return IsPlaying() && Cache::Pawn && WeaponReady() && isDefaultWeapon()
            && Cache::Weapon->IsA(AProjectileWeapon::StaticClass());
    }

    void WireframeWeapons::Tick()
    {
        for (int i = 0; i < Cache::Weapon->FirstPersonMesh->GetNumMaterials(); i++)
        {
            auto mat = Cache::Weapon->FirstPersonMesh->GetMaterial(i);
            if (!mat) continue;

            auto baseMat = mat->GetBaseMaterial();
            if (!baseMat) continue;

            baseMat->Wireframe = cfg.Misc.wireframeWeapons ? 1 : 0;
        }
    }
}