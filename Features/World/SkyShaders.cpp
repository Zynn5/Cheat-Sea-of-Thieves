#include "SkyShaders.h"
#include "Includes.h"

namespace Features
{
    SkyShaders::SkyShaders(): Xore::Module("Sky Shaders") {}

    void SkyShaders::OnExecute(float DeltaTime) { Tick(); }

    void SkyShaders::OnChange()
    {
        s_NeedActiveSkyShaders = 1;
    }

    bool SkyShaders::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && Cache::LightingController->Fog && Cache::LightingController->SkyDome)
            return 1;

        return 0;
    }

    void SkyShaders::Tick()
    {
        if (cfg.World.skyShadersRemoval != s_LastSkyShaders || cfg.World.noFog != s_LastNoFog)
        {
            s_NeedActiveSkyShaders = 1;
            s_LastSkyShaders = cfg.World.skyShadersRemoval;
            s_LastNoFog = cfg.World.noFog;
        }

        if (Cache::LightingController->SkyDome != Cache::SavedSkyDome)
        {
            s_NeedActiveSkyShaders = 1;
            Cache::SavedSkyDome = Cache::LightingController->SkyDome;
        }

        if (s_NeedActiveSkyShaders)
        {
            if (cfg.World.skyShadersRemoval)
            {
                Cache::LightingController->Fog->SetVisibility(false, true);
                Cache::LightingController->SkyDome->SetVisibility(false, true);
            }
            else
            {
                if (cfg.World.noFog)
                {
                    Cache::LightingController->Fog->SetVisibility(false, true);
                }
                else
                {
                    Cache::LightingController->Fog->SetVisibility(true, true);
                }

                Cache::LightingController->SkyDome->SetVisibility(true, true);
            }

            s_NeedActiveSkyShaders = 0;
        }
    }
}