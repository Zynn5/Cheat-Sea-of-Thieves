#include "WaterColor.h"
#include "Includes.h"

namespace Features
{
    WaterColor::WaterColor(): Xore::Module("Water Color") {}

    void WaterColor::OnExecute(float DeltaTime) { Tick(); }
    void WaterColor::OnChange() { s_NeedChange = true; }

    void WaterColor::Bootstrap(BootstrapFlag flag)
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
            SavedWaterSettings s{};
            s.Water.SaveFrom(setting->WaterColourCurve);
            s.WaterShallow.SaveFrom(setting->WaterColourShallowCurve);
            Settings.push_back(s);
        }

        s_SavedValues = true;
    }

    bool WaterColor::CanExecute()
    {
        if (IsPlaying() && Cache::LightingController && !Cache::LightingSettings.empty())
            return 1;
        return 0;
    }

    void WaterColor::Tick()
    {
        if (!s_SavedValues)
        {
            Bootstrap(BootstrapFlag::LightingReady);
            if (!s_SavedValues) return;
        }

        if (cfg.World.customWaterColor != s_LastState || s_NeedChange || Cache::LightingController != Cache::OldLightingController)
        {
            s_LastState = cfg.World.customWaterColor;
            s_NeedChange = false;

            int index = 0;
            for (auto setting : Cache::LightingSettings)
            {
                if (!setting) continue;
                if (index >= (int)Settings.size()) break;

                if (cfg.World.customWaterColor)
                {
                    UCurveLinearColor::SetCurveLinearColor(setting->WaterColourCurve,        cfg.World.waterColor);
                    UCurveLinearColor::SetCurveLinearColor(setting->WaterColourShallowCurve, cfg.World.waterColor);
                }
                else
                {
                    Settings[index].Water.RestoreTo(setting->WaterColourCurve);
                    Settings[index].WaterShallow.RestoreTo(setting->WaterColourShallowCurve);
                }
                ++index;
            }
        }
    }
}