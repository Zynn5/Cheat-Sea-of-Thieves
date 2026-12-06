#include "NoStorm.h"
#include "Includes.h"

namespace Features
{
    NoStorm::NoStorm(): Xore::Module("No Storm") {}

    void NoStorm::OnExecute(float DeltaTime) { Tick(); }

    void NoStorm::OnChange()
    {
        s_NeedActive = 1;
    }

    bool NoStorm::CanExecute()
    {
        if (IsPlaying() && StormActive() && LightingReady())
            return 1;

        return 0;
    }

    void NoStorm::Tick()
    {
        if (Cache::OldStorm != Cache::Storm)
        {
            Cache::OldStorm = Cache::Storm;
            s_NeedActive = 1;
        }

        if (s_NeedActive)
        {
            if (cfg.World.noStorm)
            {
                Cache::Storm->SetActorHiddenInGame(true);

                Cache::LightingController->RainParams.RainOcclusionDistance = 0.0f;
                Cache::LightingController->RainParams.MaxDesaturation = 0.0f;
                Cache::LightingController->RainParams.MaxRainIntensity = 0.0f;
                Cache::LightingController->RainParams.FogInscatteringDistance = 0.0f;
                Cache::LightingController->RainParams.LPVOcclusionReduction = 0.0f;
                Cache::LightingController->RainParams.MaxRainWind = 0.0f;
            }
            else
            {
                Cache::Storm->SetActorHiddenInGame(false);

                if (Cache::DefaultRainParamsSaved)
                {
                    Cache::LightingController->RainParams = Cache::DefaultRainParams;
                }
            }

            s_NeedActive = 0;
        }
    }
}