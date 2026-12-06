#include "AntiStun.h"
#include "Includes.h"

namespace Features
{
    AntiStun::AntiStun(): Xore::Module("AntiStun") {}

    bool AntiStun::CanExecute()
    {
        if (IsPlaying() && cfg.Misc.antistun && Xore::Probe::Alive(Cache::Pawn))
        {
            s_Executable = true;
            return true;
        }
        s_Executable = false;
        return false;
    }

    void AntiStun::Tick()
    {
        if (s_Stunned)
        {
            s_Stunned = false;
            ULocomotionActionStateId::PushCharacterIntoLocomotionActionState(Cache::Pawn);
        }
    }

    void AntiStun::OnCall(FActionStateConstructionInfo* Info)
    {
        if (!s_Executable)
            return;

        if (!Info || !Info->Type)
            return;

        if (Info->Type == FStunnedActionStateConstructionInfo::StaticStruct())
        {
            s_Stunned = true;
            auto Data = (FStunnedActionStateConstructionInfo*)Info->Type;
            Data->Params.LockCameraMovement = false;
        }
    }
}
