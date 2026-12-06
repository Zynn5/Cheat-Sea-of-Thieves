#include "MoonColor.h"
#include "Includes.h"

namespace Features
{
    MoonColor::MoonColor(): Xore::Module("Moon Color") {}

    void MoonColor::OnExecute(float DeltaTime) { Tick(); }
    void MoonColor::OnChange() { s_NeedChange = true; }

    void MoonColor::Bootstrap(BootstrapFlag flag)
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
            SavedMoonSettings s{};
            s.SkyDomeMoon.SaveFrom(setting->SkyDomeMoonColourCurve);
            s.SkyLight.SaveFrom(setting->SkyLightColourCurve);
            Settings.push_back(s);
        }

        s_SavedValues = true;
    }

    bool MoonColor::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && !Cache::LightingSettings.empty())
            return 1;
        return 0;
    }

    void MoonColor::Tick()
    {
        if (!s_SavedValues)
        {
            Bootstrap(BootstrapFlag::LightingReady);
            if (!s_SavedValues) return;
        }

        if (cfg.World.customMoonColor != s_LastState || s_NeedChange || Cache::LightingController != Cache::OldLightingController)
        {
            s_LastState = cfg.World.customMoonColor;
            s_NeedChange = false;

            int index = 0;
            for (auto setting : Cache::LightingSettings)
            {
                if (!setting) continue;
                if (index >= (int)Settings.size()) break;

                if (cfg.World.customMoonColor)
                {
                    UCurveLinearColor::SetCurveLinearColor(setting->SkyDomeMoonColourCurve, cfg.World.moonColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->SkyLightColourCurve,    cfg.World.moonColor);
                }
                else
                {
                    Settings[index].SkyDomeMoon.RestoreTo(setting->SkyDomeMoonColourCurve);
                    Settings[index].SkyLight.RestoreTo(setting->SkyLightColourCurve);
                }
                ++index;
            }
        }
    }
}
