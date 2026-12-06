#include "NoFogUnderwater.h"
#include "Includes.h"

namespace Features
{
    NoFogUnderwater::NoFogUnderwater(): Xore::Module("No Fog Underwater") {}

    void NoFogUnderwater::OnExecute(float DeltaTime) { Tick(); }

    void NoFogUnderwater::OnChange() {}

    void NoFogUnderwater::Bootstrap(BootstrapFlag flag)
    {
        if (flag != BootstrapFlag::LightingReady)
            return;

        if (Cache::LightingSettings.empty())
            return;

        Settings.reserve(Cache::LightingSettings.size());

        for (auto setting : Cache::LightingSettings)
        {
            if (!setting)
                continue;

            Settings.push_back({setting->FogUnderwaterMaxOpacityStatic, setting->FogUnderwaterScatterExpStatic});
        }

        s_SavedValues = true;
    }

    bool NoFogUnderwater::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && !Cache::LightingSettings.empty())
            return 1;

        return 0;
    }

    void NoFogUnderwater::Tick()
    {
        if (!s_SavedValues)
            return;

        if (cfg.World.noFogUnderwater != s_LastNoFogUnderwater || Cache::LightingController != Cache::OldLightingController)
        {
            s_LastNoFogUnderwater = cfg.World.noFogUnderwater;
            Cache::OldLightingController = Cache::LightingController;

            int index = 0;

            for (auto setting : Cache::LightingSettings)
            {
                if (!setting)
                    continue;

                if (index >= Settings.size())
                    break;

                if (cfg.World.noFogUnderwater)
                {
                    setting->FogUnderwaterMaxOpacityStatic = 0.f;
                    setting->FogUnderwaterScatterExpStatic = 0.f;
                }
                else
                {
                    setting->FogUnderwaterMaxOpacityStatic = Settings[index].FogUnderwaterMaxOpacityStatic;
                    setting->FogUnderwaterScatterExpStatic = Settings[index].FogUnderwaterScatterExpStatic;
                }

                ++index;
            }
        }
    }
}