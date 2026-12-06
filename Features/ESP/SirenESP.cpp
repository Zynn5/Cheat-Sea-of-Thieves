#include "SirenESP.h"
#include "Includes.h"

namespace Features
{
    SirenESP::SirenESP() : Xore::Module("SirenESP") {}

    bool SirenESP::CanExecute()
    {
        return cfg.ESP.SirenESP.enable && IsPlaying() && SirensExist();
    }

    void SirenESP::Tick()
    {
        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y);

        for (ASirenPawn* siren : Cache::Sirens)
        {
            if (!siren) continue;

            float currentHp = 100.f;
            float maxHp = 100.f;
            if (siren->HealthComponent)
            {
                currentHp = siren->HealthComponent->CurrentHealthInfo.Health;
                maxHp = siren->HealthComponent->MaxHealth;
                if (maxHp <= 0.f) maxHp = 100.f;
                if (currentHp <= 0.f) continue;
            }

            const FVector location = siren->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.SirenESP.maxDistance) continue;

            FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, location);
            FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);
            if (abs(delta.Yaw) >= 85.0f) continue;

            FVector headWorld = location; headWorld.Z += 100.f;
            FVector footWorld = location; footWorld.Z -= 100.f;

            Vector2 headPos, footPos;
            if (!WorldToScreen({ headWorld.X, headWorld.Y, headWorld.Z }, &headPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov) ||
                !WorldToScreen({ footWorld.X, footWorld.Y, footWorld.Z }, &footPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            const float height = abs(footPos.y - headPos.y);
            if (height < 1.f) continue;
            const float width   = height * 0.5f;
            const float topY    = min(headPos.y, footPos.y);
            const float bottomY = max(headPos.y, footPos.y);
            const float centerX = headPos.x;
            const float leftX   = centerX - width * 0.5f;
            const float rightX  = centerX + width * 0.5f;

            ImColor boxColor(cfg.ESP.SirenESP.color);

            Overlay::worldDL->AddRect(ImVec2(leftX, topY), ImVec2(rightX, bottomY), boxColor, 0.f, 0, 1.5f);

            char labelBuf[64];
            snprintf(labelBuf, sizeof(labelBuf), "Siren [%.0fm]", dist);
            float textW = ImGui::CalcTextSize(labelBuf).x;
            Overlay::worldDL->AddText(nullptr, 13.f, ImVec2(centerX - textW * 0.5f, topY - 15.f), ImColor(1.f, 1.f, 1.f, 1.f), labelBuf);

            if (cfg.ESP.SirenESP.tracers)
                Overlay::worldDL->AddLine(screenCenter, ImVec2(footPos.x, footPos.y), ImColor(cfg.ESP.SirenESP.tracelineColor), 1.5f);

            if (cfg.ESP.SirenESP.healthBar && siren->HealthComponent)
            {
                const float barW       = 4.0f;
                const float barSpacing = 4.0f;
                const float hp         = max(0.f, min(1.f, currentHp / maxHp));
                const float barH       = bottomY - topY;
                const float barX       = leftX - barSpacing - barW;
                Overlay::worldDL->AddRectFilled(ImVec2(barX, topY), ImVec2(barX + barW, bottomY), ImColor(0.f, 0.f, 0.f, 0.6f));
                const float fillH = barH * hp;
                Overlay::worldDL->AddRectFilled(ImVec2(barX, bottomY - fillH), ImVec2(barX + barW, bottomY), ImColor(1.f - hp, hp, 0.f, 1.f));
            }
        }
    }
}
