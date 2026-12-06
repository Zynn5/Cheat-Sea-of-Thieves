#include "NoTurbulence.h"
#include "Includes.h"

namespace Features
{
    NoTurbulence::NoTurbulence() : Xore::Module("NoTurbulence") {}

    bool NoTurbulence::CanExecute()
    {
        return IsPlaying() && Xore::Probe::Alive(Cache::Pawn);
    }

    void NoTurbulence::Tick()
    {
        for (auto wheel : Cache::Wheels)
        {
            if (!wheel) continue;
            float& drift = wheel->WheelAnimationProps.TurbulenceMaxDriftSpeed;
            if (!std::isfinite(drift)) continue;
            if (cfg.Misc.noTurbulence)
            {
                drift = 0.f;
            }
            else
            {
                if (drift == 0.f)
                    drift = kDefaultDrift;
            }
        }
    }
}
