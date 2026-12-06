#include "TimeChanger.h"
#include "Includes.h"

namespace Features
{
    TimeChanger::TimeChanger(): Xore::Module("Time Changer") {}

    bool TimeChanger::CanExecute()
    {
        return IsPlaying() && LightingReady();
    }

    void TimeChanger::Tick()
    {
        Cache::LightingController->IsFixedTimeOfDay = cfg.World.customTod;

        if (cfg.World.customTod)
        {
            Cache::LightingController->FixedTimeOfDay = cfg.World.time;
        }
    }
}