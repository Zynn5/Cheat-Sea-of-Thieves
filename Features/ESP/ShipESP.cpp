#include "ShipESP.h"
#include "Includes.h"

namespace Features
{
    ShipESP::ShipESP(): Xore::Module("ShipESP") {}

    bool ShipESP::CanExecute()
    {
        if (cfg.ESP.ShipESP.enable && IsPlaying() && Cache::Controller && Cache::Pawn && ShipsExist())
            return 1;

        return 0;
    }

    void ShipESP::Tick()
    {

        for (auto ship : Cache::Ships)
        {
            if (!ship) continue;

            const char* shiptype = "Unknown";
            bool isAiShip = 0;

            if (ship->CompareName("BP_Small"))
            {
                shiptype = "Sloop";
            }
            else if (ship->CompareName("BP_Medium"))
            {
                shiptype = "Brigantine";
            }
            else if (ship->CompareName("BP_Large"))
            {
                shiptype = "Galleon";
            }
            else if (ship->CompareName("AISmall"))
            {
                shiptype = "Sloop AI";
                isAiShip = 1;
            }
            else if (ship->CompareName("AILarge"))
            {
                shiptype = "Galleon AI";
                isAiShip = 1;
            }

            if (!cfg.ESP.ShipESP.showAI && isAiShip)
                continue;

            auto Water = ship->GetInternalWater();
            if (!Water) continue;

            float internalWater = Water->GetNormalizedWaterAmount();
            bool isMyShip = (ship == Cache::MyShip);

            const FVector location = ship->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            Vector2 screenPos;

            if (!WorldToScreen(Vector3(location.X, location.Y, location.Z + 3000.f), &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            ImU32 textColor = isMyShip ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 0, 0, 255);
            ImU32 barColor = isMyShip ? IM_COL32(80, 220, 80, 220) : IM_COL32(220, 80, 80, 220);

            char buf[64];
            snprintf(buf, sizeof(buf), "%s [%.0fm]", shiptype, dist);

            ImVec2 textSize = ImGui::CalcTextSize(buf);
            ImU32 colBg = IM_COL32(0, 0, 0, 150);

            ImVec2 p0(screenPos.x - textSize.x * 0.5f - 4.0f, screenPos.y - 2.0f);
            ImVec2 p1(screenPos.x + textSize.x * 0.5f + 4.0f, screenPos.y + textSize.y + 2.0f);

            Overlay::worldDL->AddRectFilled(p0, p1, colBg, 3.0f);
            Overlay::worldDL->AddText(ImVec2(p0.x + 1, p0.y + 1), IM_COL32(0, 0, 0, 200), buf);
            Overlay::worldDL->AddText(p0, textColor, buf);

            float barHeight = 4.0f;
            float barWidth = textSize.x + 4.0f;
            float barX = p0.x;
            float barY = p1.y + 2.0f;
            float water = clampf(internalWater, 0.f, 1.f);

            ImVec2 barTL(barX, barY);
            ImVec2 barBR(barX + barWidth, barY + barHeight);
            float filledX = barBR.x - (barWidth * water);

            Overlay::worldDL->AddRectFilled(barTL, barBR, barColor, 1.0f);
            Overlay::worldDL->AddRectFilled(ImVec2(filledX, barTL.y), barBR, IM_COL32(0, 0, 0, 200), 1.0f);

            if (cfg.ESP.ShipESP.showHoles)
            {
                auto damage = ship->GetHullDamage();
                if (damage)
                {
                    auto holes = damage->ActiveHullDamageZones;

                    if (holes.Data && holes.Count > 0 && holes.Count < 50)
                    {
                        for (auto h = 0u; h < holes.Count; h++)
                        {
                            auto hole = holes[h];
                            if (!hole) continue; 

                            FVector holeLocation = hole->K2_GetActorLocation();
                            if (holeLocation.IsZero()) continue;

                            Vector2 holeScreenPos;
                            if (!WorldToScreen(Vector3(holeLocation.X, holeLocation.Y, holeLocation.Z), &holeScreenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                                continue;

                            ImU32 red = IM_COL32(255, 0, 0, 255);
                            float size = 5.0f;

                            Overlay::worldDL->AddLine(ImVec2(holeScreenPos.x - size, holeScreenPos.y + size), ImVec2(holeScreenPos.x + size, holeScreenPos.y - size), red, 1.5f);
                            Overlay::worldDL->AddLine(ImVec2(holeScreenPos.x - size, holeScreenPos.y - size), ImVec2(holeScreenPos.x + size, holeScreenPos.y + size), red, 1.5f);
                        }
                    }
                }
            }
        }

        /*for (auto ship : Cache::FarShips) // to much lags idk why
        {
            if (!ship) continue;

            const char* shiptype = "Unknown";
            bool isAiShip = 0;

            if (ship->CompareName("BP_Small"))
            {
                shiptype = "Far Sloop";
            }
            else if (ship->CompareName("BP_Medium"))
            {
                shiptype = "Far Brigantine";
            }
            else if (ship->CompareName("BP_Large"))
            {
                shiptype = "Far Galleon";
            }
            else
            {
                continue;
            }


            const FVector location = ship->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist > 6000.f) continue;
            Vector2 screenPos;

            if (!WorldToScreen(Vector3(location.X, location.Y, location.Z + 3050.f), &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            ImU32 textColor =  IM_COL32(255, 0, 0, 255);

            char buf[64];
            snprintf(buf, sizeof(buf), "%s [%.0fm]", shiptype, dist);

            ImVec2 textSize = ImGui::CalcTextSize(buf);
            ImU32 colBg = IM_COL32(0, 0, 0, 150);

            ImVec2 p0(screenPos.x - textSize.x * 0.5f - 4.0f, screenPos.y - 2.0f);
            ImVec2 p1(screenPos.x + textSize.x * 0.5f + 4.0f, screenPos.y + textSize.y + 2.0f);

            Overlay::worldDL->AddRectFilled(p0, p1, colBg, 3.0f);
            Overlay::worldDL->AddText(ImVec2(p0.x + 1, p0.y + 1), IM_COL32(0, 0, 0, 200), buf);
            Overlay::worldDL->AddText(p0, textColor, buf);

        }*/

        if (cfg.ESP.ShipESP.showAI && !Cache::GhostShips.empty() && Flags::foundGhostShips)
        {
            for (auto ghostShipActor : Cache::GhostShips)
            {
                if (!ghostShipActor) continue;
                auto ghostShip = (AAggressiveGhostShip*)ghostShipActor;

                const FVector location = ghostShip->K2_GetActorLocation();
                if (location.IsZero()) continue;

                const float dist = Cache::location.DistTo(location) * 0.01f;
                Vector2 screenPos;

                if (!WorldToScreen(Vector3(location.X, location.Y, location.Z + 3000.f), &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                    continue;

                int shots = clampf(ghostShip->NumShotsLeftToKill, 0.f, 20.f);

                ImU32 textColor = IM_COL32(255, 100, 100, 255);
                ImU32 barColor = IM_COL32(235, 60, 60, 240);
                ImU32 colBg = IM_COL32(0, 0, 0, 150);

                char buf[64];
                snprintf(buf, sizeof(buf), "Ghost Ship [%.0fm]", dist);

                ImVec2 textSize = ImGui::CalcTextSize(buf);

                ImVec2 p0(screenPos.x - textSize.x * 0.5f - 4.0f, screenPos.y - 2.0f);
                ImVec2 p1(screenPos.x + textSize.x * 0.5f + 4.0f, screenPos.y + textSize.y + 2.0f);

                Overlay::worldDL->AddRectFilled(p0, p1, colBg, 3.0f);
                Overlay::worldDL->AddText(ImVec2(p0.x + 1, p0.y + 1), IM_COL32(0, 0, 0, 200), buf);
                Overlay::worldDL->AddText(p0, textColor, buf);

                if (shots > 0)
                {
                    float barW = 5.0f; 
                    float barH = 16.0f; 
                    float gap = 3.0f;  

                    float totalW = (shots * barW) + ((shots - 1) * gap);
                    float startX = screenPos.x - (totalW * 0.5f);
                    float startY = p1.y + 5.0f;

                    for (int i = 0; i < shots; i++)
                    {
                        ImVec2 bMin(startX + i * (barW + gap), startY);
                        ImVec2 bMax(bMin.x + barW, startY + barH);

                        Overlay::worldDL->AddRectFilled(ImVec2(bMin.x - 1.0f, bMin.y - 1.0f), ImVec2(bMax.x + 1.0f, bMax.y + 1.0f), IM_COL32(0, 0, 0, 230), 1.5f);
                        Overlay::worldDL->AddRectFilled(bMin, bMax, barColor, 1.0f);
                    }
                }
            }
        }
    }
}