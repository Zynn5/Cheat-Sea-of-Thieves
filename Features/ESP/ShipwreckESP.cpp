#include "ShipwreckESP.h"
#include "Includes.h"

namespace Features
{
    ShipwreckESP::ShipwreckESP() : Xore::Module("ShipwreckESP") {}

    bool ShipwreckESP::CanExecute()
    {
        return cfg.ESP.ShipwreckESP.enable && IsPlaying() && ShipwrecksExist();
    }

    void ShipwreckESP::Tick()
    {
        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y);

        for (AShipwreck* wreck : Cache::Shipwrecks)
        {
            if (!wreck) continue;

            const FVector location = wreck->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.ShipwreckESP.maxDistance) continue;

            Vector2 screenPos;
            if (!WorldToScreen({ location.X, location.Y, location.Z }, &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            ImColor col(cfg.ESP.ShipwreckESP.color);

            char labelBuf[64];
            snprintf(labelBuf, sizeof(labelBuf), "Shipwreck [%.0fm]", dist);
            float textW = ImGui::CalcTextSize(labelBuf).x;
            Overlay::worldDL->AddText(nullptr, 13.f, ImVec2(screenPos.x - textW * 0.5f, screenPos.y - 8.f), col, labelBuf);

            if (cfg.ESP.ShipwreckESP.tracers)
                Overlay::worldDL->AddLine(screenCenter, ImVec2(screenPos.x, screenPos.y), ImColor(cfg.ESP.ShipwreckESP.tracelineColor), 1.5f);
        }
    }
}
