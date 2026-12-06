#include "SunColor.h"
#include "Includes.h"

namespace Features
{
    SunColor::SunColor(): Xore::Module("Sun Color") {}

    void SunColor::OnExecute(float DeltaTime) { Tick(); }
    void SunColor::OnChange() { s_NeedChange = true; }

    void SunColor::Bootstrap(BootstrapFlag flag)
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
            SavedSunSettings s{};
            s.LightSun.SaveFrom(setting->LightSunColourCurve);
            s.CloudSun.SaveFrom(setting->CloudSunlightColourCurve);
            s.SkyDomeSun.SaveFrom(setting->SkyDomeSunColourCurve);
            Settings.push_back(s);
        }

        s_SavedValues = true;
    }

    bool SunColor::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && !Cache::LightingSettings.empty())
            return 1;
        return 0;
    }

    void SunColor::Tick()
    {
        if (!s_SavedValues)
        {
            Bootstrap(BootstrapFlag::LightingReady);
            if (!s_SavedValues) return;
        }

        if (cfg.World.customSunColor != s_LastState || s_NeedChange || Cache::LightingController != Cache::OldLightingController)
        {
            s_LastState = cfg.World.customSunColor;
            s_NeedChange = false;

            int index = 0;
            for (auto setting : Cache::LightingSettings)
            {
                if (!setting) continue;
                if (index >= (int)Settings.size()) break;

                if (cfg.World.customSunColor)
                {
                    UCurveLinearColor::SetCurveLinearColor(setting->LightSunColourCurve,      cfg.World.sunColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->CloudSunlightColourCurve,  cfg.World.sunColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->SkyDomeSunColourCurve,     cfg.World.sunColor);
                }
                else
                {
                    Settings[index].LightSun.RestoreTo(setting->LightSunColourCurve);
                    Settings[index].CloudSun.RestoreTo(setting->CloudSunlightColourCurve);
                    Settings[index].SkyDomeSun.RestoreTo(setting->SkyDomeSunColourCurve);
                }
                ++index;
            }
        }
    }
}