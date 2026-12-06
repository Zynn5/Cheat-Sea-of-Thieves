#include "SkyColor.h"
#include "Includes.h"

namespace Features
{
    SkyColor::SkyColor(): Xore::Module("Sky Color") {}

    void SkyColor::OnExecute(float DeltaTime) { Tick(); }
    void SkyColor::OnChange() { s_NeedChange = true; }

    bool SkyColor::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && Cache::LightingController->SkyLight)
            return 1;

        return 0;
    }

    void SkyColor::Tick()
    {
        static bool s_LastState = false;

        if (Cache::OldSkyLight != Cache::LightingController->SkyLight)
        {
            Cache::OldSkyLight = Cache::LightingController->SkyLight;
            s_NeedChange = true;
        }

        if (cfg.World.customSkyColor != s_LastState || s_NeedChange)
        {
            s_LastState = cfg.World.customSkyColor;

            if (cfg.World.customSkyColor && Cache::LightingController && Cache::LightingController->SkyLight)
            {
                FColor col((uint8_t)(cfg.World.skyColor[0] * 255.f),(uint8_t)(cfg.World.skyColor[1] * 255.f),(uint8_t)(cfg.World.skyColor[2] * 255.f),(uint8_t)(cfg.World.skyColor[3] * 255.f));
                Cache::LightingController->SkyLight->SetOcclusionTint(col);
            }

            else 
            {
                Cache::LightingController->SkyLight->SetOcclusionTint(FColor(0,0,0,0));
            }

            s_NeedChange = false;
        }
    }
}