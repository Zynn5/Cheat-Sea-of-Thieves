#include "RowboatESP.h"
#include "Includes.h"

namespace Features
{
    RowboatESP::RowboatESP() : Xore::Module("RowboatESP") {}

    bool RowboatESP::CanExecute()
    {
        return cfg.ESP.RowboatESP.enable && IsPlaying() && Cache::Controller && Cache::Pawn && RowboatsExist();
    }

    void RowboatESP::Tick()
    {
        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y);

        for (ARowboat* rowboat : Cache::Rowboats)
        {
            if (!rowboat) continue;

            const FVector location = rowboat->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.RowboatESP.maxDistance) continue;

            Vector2 screenPos;
            if (!WorldToScreen({ location.X, location.Y, location.Z }, &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            ImColor col(cfg.ESP.RowboatESP.color);

            char labelBuf[64];
            snprintf(labelBuf, sizeof(labelBuf), "Rowboat [%.0fm]", dist);
            float textW = ImGui::CalcTextSize(labelBuf).x;
            Overlay::worldDL->AddText(nullptr, 13.f, ImVec2(screenPos.x - textW * 0.5f, screenPos.y - 8.f), col, labelBuf);

            if (cfg.ESP.RowboatESP.tracers)
                Overlay::worldDL->AddLine(screenCenter, ImVec2(screenPos.x, screenPos.y), ImColor(cfg.ESP.RowboatESP.tracelineColor), 1.5f);
        }
    }
}
