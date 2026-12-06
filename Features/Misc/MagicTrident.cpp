#include "MagicTrident.h"
#include "Includes.h"
#include <cfloat>

namespace Features
{
    MagicTrident::MagicTrident(): Xore::Module("MagicTrident") {}

    bool MagicTrident::CanExecute()
    {
        if (IsPlaying() && cfg.Misc.magicTrident && Xore::Probe::Alive(Cache::Pawn) && !Cache::Players.empty())
        {
            s_Executable = true;
            return true;
        }
        s_Executable = false;
        return false;
    }

    void MagicTrident::Tick()
    {
        s_HasTarget = false;

        float bestDist = FLT_MAX;

        for (auto* player : Cache::Players)
        {
            if (!player || player == Cache::Pawn || player->IsDead())
                continue;

            if (AActor::AreCharactersInSameCrew(Cache::Pawn, player))
                continue;

            const FVector loc = player->K2_GetActorLocation();
            if (loc.IsZero())
                continue;

            const float dist = Cache::location.DistTo(loc);
            if (dist < bestDist)
            {
                bestDist = dist;
                s_TargetLocation = loc;
                s_HasTarget = true;
            }
        }
    }

    void MagicTrident::OnCall(FSerialisedRpc* RPC)
    {
        if (!s_Executable || !s_HasTarget)
            return;

        if (RPC->ContentsType == FFireLaunchableShotRpc::StaticStruct())
        {
            auto* event = reinterpret_cast<FFireLaunchableShotRpc*>(RPC->Data->RPC);
            if (!event)
                return;

            auto& aim_data = event->Request.RemoteAimData;
            auto& aim_position = aim_data.AimData.AimPosition;
            auto& aim_direction = aim_data.AimData.AimDirection;

            if (aim_data.AimData.AimBase)
            {
                const auto transform = aim_data.AimData.AimBaseTransform;
                aim_position = transform.InverseTransformPosition(s_TargetLocation);
                aim_direction = transform.InverseTransformVector(s_TargetLocation);
            }
            else
            {
                aim_position = s_TargetLocation;
                aim_direction = FVector(0.f, 0.f, -1.f);
            }
        }
    }
}
