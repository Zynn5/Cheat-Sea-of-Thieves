#include "OldHitMarker.h"
#include "Includes.h"

namespace Features
{
    OldHitMarker::OldHitMarker(): Xore::Module("OldHitMarker") {}

    bool OldHitMarker::CanExecute()
    {
        if (IsPlaying() && cfg.Misc.oldHitMarker)
        {
            s_Executable = true;
            return true;
        }
        s_Executable = false;
        return false;
    }

    void OldHitMarker::Tick() {}

    void OldHitMarker::OnCall(void* DispatcherComponent, UScriptStruct*& EventStruct, UScriptStruct*& ExtraStruct, void*& Payload)
    {
        if (!s_Executable || !EventStruct)
            return;

        if (EventStruct == FEventPlayerControllerHitNotification::StaticStruct() || EventStruct == FEventPlayerControllerKillNotification::StaticStruct())
        {
            static FEventPlayerControllerHitNotificationOld OldHit;
            OldHit.PlaySfx = true;

            EventStruct = FEventPlayerControllerHitNotificationOld::StaticStruct();
            Payload     = &OldHit;
        }
    }
}
