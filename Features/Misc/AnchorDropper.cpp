#include "AnchorDropper.h"
#include "Includes.h"

namespace Features
{
    AnchorDropper::AnchorDropper() : Xore::Module("AnchorDropper") {}

    bool AnchorDropper::CanExecute()
    {
        return IsPlaying() && cfg.Misc.anchorDropper && Xore::Probe::Alive(Cache::Pawn) && !Attached();
    }

    void AnchorDropper::Tick()
    {
        uint64_t now = GetTickCount64();
        if (now - s_LastDropTime < kCooldownMs) return;

        for (auto capstan : Cache::Capstans)
        {
            if (!capstan) continue;

            if (Cache::location.DistTo(capstan->K2_GetActorLocation()) > kRadiusUU) continue;

            if (Cache::Pawn->GetCurrentShip() && Cache::Pawn->GetCurrentShip() != Cache::MyShip)
            {
                capstan->Release();
                Cache::Pawn->Interact(capstan);
                s_LastDropTime = now;
            }

            break;
        }
    }
}
