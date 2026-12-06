#include "MobESP.h"
#include "Includes.h"

namespace Features
{
    MobESP::MobESP() : Xore::Module("MobESP") {}

    bool MobESP::CanExecute()
    {
        return cfg.ESP.MobESP.enable && IsPlaying() && Cache::Controller && Cache::Pawn && MobsExist();
    }

    const char* MobESP::GetMobName(AAthenaAICharacter* mob)
    {
        if (!mob) return "Mob";

        if (AOceanCrawlerAICharacter::StaticClass() && mob->IsA(AOceanCrawlerAICharacter::StaticClass()))
        {
            const char* raw = mob->GetNameFast();
            if (raw)
            {
                if (strstr(raw, "Hermit")) return "Ocean Crawler (Hermit)";
                if (strstr(raw, "Eel"))    return "Ocean Crawler (Eel)";
                if (strstr(raw, "Crab"))   return "Ocean Crawler (Crab)";
            }
            return "Ocean Crawler";
        }

        const char* raw = mob->GetNameFast();
        if (raw)
        {
            if (strstr(raw, "Phantom"))    return "Phantom";
            if (strstr(raw, "Ghost"))      return "Ghost";

            if (strstr(raw, "GrayMarrow") || strstr(raw, "Graymarrow")) return "Graymarrow";
            if (strstr(raw, "GoldHoarder")) return "Gold Hoarder";
            if (strstr(raw, "Briggsy"))     return "Captain Briggsy";
            if (strstr(raw, "AshenLord") || strstr(raw, "Lord")) return "Ashen Lord";
            if (strstr(raw, "Captain"))     return "Skeleton Captain";

            if (strstr(raw, "Metal") || strstr(raw, "Gold"))       return "Gold Skeleton";
            if (strstr(raw, "Shadow"))                             return "Shadow Skeleton";
            if (strstr(raw, "Plant"))                              return "Plant Skeleton";
            if (strstr(raw, "Ash") || strstr(raw, "Ashen"))        return "Ashen Skeleton";
            if (strstr(raw, "Coral"))                              return "Coral Skeleton";
            if (strstr(raw, "Soulflame"))                          return "Soulflame Skeleton";
        }

        return "Skeleton";
    }

    void MobESP::Tick()
    {
        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y * 0.5f);

        for (auto mob : Cache::Mobs)
        {
            if (!mob) continue;
            if (mob->IsDead()) continue;

            float currentHp = 100.f;
            float maxHp = 100.f;
            if (mob->HealthComponent)
            {
                currentHp = mob->HealthComponent->CurrentHealthInfo.Health;
                maxHp = mob->HealthComponent->MaxHealth;
                if (maxHp <= 0.f) maxHp = 100.f;
                if (currentHp <= 0.0f) continue;
            }

            const FVector location = mob->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.MobESP.maxDistance) continue;

            FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, location);
            FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);
            if (abs(delta.Yaw) >= 85.0f) continue;

            FVector headWorld = location;
            headWorld.Z += 95.f;
            FVector footWorld = location;
            footWorld.Z -= 90.f;

            Vector2 headPos, footPos;
            if (!WorldToScreen({ headWorld.X, headWorld.Y, headWorld.Z }, &headPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov) ||
                !WorldToScreen({ footWorld.X, footWorld.Y, footWorld.Z }, &footPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
            {
                continue;
            }

            const float height = abs(footPos.y - headPos.y);
            const float width = height * 0.45f;

            float topY = min(headPos.y, footPos.y);
            float bottomY = max(headPos.y, footPos.y);
            float leftX = headPos.x - (width * 0.5f);
            float rightX = headPos.x + (width * 0.5f);

            if (cfg.ESP.MobESP.box)
            {
                ImVec4 boxColor = cfg.ESP.MobESP.boxColor;
                switch (cfg.ESP.MobESP.boxtype)
                {
                case 0:
                    Render2DBox(Overlay::worldDL, headPos, footPos, height, width, boxColor);
                    break;
                case 1:
                    Render2DCornerBox(Overlay::worldDL, leftX, topY, width, height, ImGui::GetColorU32(boxColor));
                    break;
                case 2:
                {
                    FVector center = (headWorld + footWorld) * 0.5f;
                    float halfHeight = (headWorld.Z - footWorld.Z) * 0.5f;
                    FVector ext = { 35.f, 35.f, halfHeight };
                    Render3DBox(Overlay::worldDL, center, ext, mob->K2_GetActorRotation(), boxColor, Cache::cameraloc, Cache::camerarot, Cache::camerafov);
                    break;
                }
                default:
                    Render2DBox(Overlay::worldDL, headPos, footPos, height, width, boxColor);
                    break;
                }
            }

            if (cfg.ESP.MobESP.tracers)
            {
                ImVec2 mobCenter(headPos.x, (headPos.y + footPos.y) * 0.5f);
                ImU32 tracerColor = ImGui::ColorConvertFloat4ToU32(cfg.ESP.MobESP.tracelineColor);
                Overlay::worldDL->AddLine(screenCenter, mobCenter, tracerColor, 1.5f);
            }

            if (cfg.ESP.MobESP.health)
            {
                const float barWidth = 4.0f;
                const float barSpacing = 4.0f;
                const float healthPercent = clampf(currentHp / maxHp, 0.0f, 1.0f);
                const float barHeight = bottomY - topY;

                float barX = leftX - barSpacing - barWidth;
                ImVec2 bgMin(barX, topY);
                ImVec2 bgMax(barX + barWidth, bottomY);

                float filledHeight = barHeight * healthPercent;
                ImVec2 fillMin(barX, bottomY - filledHeight);
                ImVec2 fillMax(barX + barWidth, bottomY);

                ImU32 hpColor = IM_COL32((int)((1.0f - healthPercent) * 255.f), (int)(healthPercent * 255.f), 30, 255);

                Overlay::worldDL->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 180));
                Overlay::worldDL->AddRectFilled(fillMin, fillMax, hpColor);
                Overlay::worldDL->AddRect(bgMin, bgMax, IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
            }

            {
                const char* name = GetMobName(mob);
                char label[64];
                sprintf_s(label, "%s [%.0fm]", name, dist);

                float scale = clampf(1.2f - (dist * 0.02f), 0.6f, 1.2f) * 0.9f;
                ImFont* font = ImGui::GetFont();
                float fontSize = ImGui::GetFontSize() * scale;

                ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label);
                float centerX = (leftX + rightX) * 0.5f;
                ImVec2 textPos(centerX - (textSize.x * 0.5f), topY - textSize.y - 4.f);

                ImVec2 bgMin(textPos.x - 4.f, textPos.y - 2.f);
                ImVec2 bgMax(textPos.x + textSize.x + 4.f, textPos.y + textSize.y + 2.f);

                Overlay::worldDL->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 120), 4.f);
                Overlay::worldDL->AddText(font, fontSize, textPos, ImGui::ColorConvertFloat4ToU32(cfg.ESP.MobESP.nameColor), label);
            }
        }
    }
}
