#include "AutoSwap.h"
#include "Includes.h"

namespace Features
{
    AutoSwap::AutoSwap(): Xore::Module("AutoSwap") {}

    bool AutoSwap::CanExecute()
    {
        return IsPlaying() && cfg.Misc.autoSwap && Cache::Pawn && Cache::Pawn->InventoryManipulatorComponent;
    }

    void AutoSwap::Tick()
    {
        if (s_SwapWeapon)
        {
            s_SwapWeapon = false;
            Cache::Pawn->InventoryManipulatorComponent->CycleItemCategory(UWeaponItemCategory::StaticClass());
        }
    }

    void AutoSwap::OnCall(FSerialisedRpc* RPC)
    {
        if (RPC->ContentsType == FFireWeaponOnServerRpc::StaticStruct())
        {
            s_SwapWeapon = true;
        }
    }
}