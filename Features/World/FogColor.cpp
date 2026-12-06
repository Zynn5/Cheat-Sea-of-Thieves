#include "FogColor.h"
#include "Includes.h"

namespace Features
{
    FogColor::FogColor(): Xore::Module("Fog Color") {}

    void FogColor::OnExecute(float DeltaTime) { Tick(); }
    void FogColor::OnChange() { s_NeedChange = true; }

    void FogColor::Bootstrap(BootstrapFlag flag)
    {
        if (flag != BootstrapFlag::LightingReady)
            return;

        if (s_SavedValues)
            return;

        if (Cache::LightingSettings.empty())
            return;

        Settings.clear();
        Settings.reserve(Cache::LightingSettings.size());

        for (auto setting : Cache::LightingSettings)
        {
            if (!setting) continue;
            SavedFogSettings s{};
            s.FogAway.SaveFrom(setting->FogColourAwayCurve);
            s.FogTowards.SaveFrom(setting->FogColourTowardsCurve);
            s.FogAwayFar.SaveFrom(setting->FogColourAwayFarCurve);
            s.FogUnderwater.SaveFrom(setting->FogColourUnderwaterCurve);
            Settings.push_back(s);
        }

        s_SavedValues = true;
    }

    bool FogColor::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && !Cache::LightingSettings.empty())
            return 1;
        return 0;
    }

    void FogColor::Tick()
    {
        if (!s_SavedValues)
        {
            Bootstrap(BootstrapFlag::LightingReady);
            if (!s_SavedValues) return;
        }

        if (cfg.World.customFogColor != s_LastState || s_NeedChange || Cache::LightingController != Cache::OldLightingController)
        {
            s_LastState = cfg.World.customFogColor;
            s_NeedChange = false;

            int index = 0;
            for (auto setting : Cache::LightingSettings)
            {
                if (!setting) continue;
                if (index >= (int)Settings.size()) break;

                if (cfg.World.customFogColor)
                {
                    UCurveLinearColor::SetCurveLinearColor(setting->FogColourAwayCurve,       cfg.World.fogColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->FogColourTowardsCurve,    cfg.World.fogColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->FogColourAwayFarCurve,    cfg.World.fogColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->FogColourUnderwaterCurve, cfg.World.fogColor);
                }
                else
                {
                    Settings[index].FogAway.RestoreTo(setting->FogColourAwayCurve);
                    Settings[index].FogTowards.RestoreTo(setting->FogColourTowardsCurve);
                    Settings[index].FogAwayFar.RestoreTo(setting->FogColourAwayFarCurve);
                    Settings[index].FogUnderwater.RestoreTo(setting->FogColourUnderwaterCurve);
                }
                ++index;
            }
        }
    }
}