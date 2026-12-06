#include "MermaidESP.h"
#include "Includes.h"

namespace Features
{
    MermaidESP::MermaidESP() : Xore::Module("MermaidESP") {}

    bool MermaidESP::CanExecute()
    {
        return cfg.ESP.MermaidESP.enable && IsPlaying() && MermaidsExist();
    }

    void MermaidESP::Tick()
    {
        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y);

        for (AMermaid* mermaid : Cache::Mermaids)
        {
            if (!mermaid) continue;

            if (mermaid->MermaidState == 2) continue;

            const FVector location = mermaid->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.MermaidESP.maxDistance) continue;

            Vector2 screenPos;
            if (!WorldToScreen({ location.X, location.Y, location.Z }, &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            ImColor col(cfg.ESP.MermaidESP.color);

            char labelBuf[64];
            snprintf(labelBuf, sizeof(labelBuf), "~ Mermaid [%.0fm]", dist);
            float textW = ImGui::CalcTextSize(labelBuf).x;
            Overlay::worldDL->AddText(nullptr, 13.f, ImVec2(screenPos.x - textW * 0.5f, screenPos.y - 7.f), col, labelBuf);

            if (cfg.ESP.MermaidESP.tracers)
            {
                Overlay::worldDL->AddLine(
                    screenCenter,
                    ImVec2(screenPos.x, screenPos.y),
                    ImColor(cfg.ESP.MermaidESP.tracelineColor), 1.0f);
            }
        }
    }
}
