#include "NoFog.h"
#include "Includes.h"

namespace Features
{
    NoFog::NoFog(): Xore::Module("No Fog") {}

    bool NoFog::CanExecute()
    {
        return IsPlaying() && Cache::LightingController && Cache::LightingController->Fog;
    }

    void NoFog::OnChange()
    {
        s_NeedActiveFog = true;
    }

    void NoFog::Tick()
    {
        if (cfg.World.noFog != s_LastNoFog || cfg.World.skyShadersRemoval != s_LastSkyShaders)
        {
            s_NeedActiveFog  = true;
            s_LastNoFog      = cfg.World.noFog;
            s_LastSkyShaders = cfg.World.skyShadersRemoval;
        }

        if (Cache::LightingController->Fog != Cache::SavedFog)
        {
            s_NeedActiveFog  = true;
            Cache::SavedFog = Cache::LightingController->Fog;
        }

        if (s_NeedActiveFog)
        {
            Cache::LightingController->Fog->SetVisibility(
                !(cfg.World.noFog || cfg.World.skyShadersRemoval), true);
            s_NeedActiveFog = false;
        }
    }
}