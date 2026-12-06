#include "PlayerESP.h"
#include "Includes.h"

namespace Features
{
	PlayerESP::PlayerESP(): Xore::Module("PlayerESP") {}

	void PlayerESP::Sleep()
	{
		if (IsPlaying()) Flags::cleanCham = 1;
	}

	bool PlayerESP::CanExecute()
	{
        if (cfg.ESP.PlayerESP.enable && IsPlaying() && Cache::Controller && Cache::Pawn && PlayersExist())
            return 1;

        return 0;
	}

    void PlayerESP::Tick()
    {

        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y * 0.5f);

        for (auto player : Cache::Players)
        {
            if (!player) continue;
            if (player == Cache::Pawn) continue;
            if (!player->IsA(AAthenaPlayerCharacter::StaticClass())) continue;
            if (player->IsDead()) continue;
            if (!player->Mesh) continue;

            auto Mesh = (USkinnedMeshComponent*)player->GetThirdPersonMeshComponent();
            if (!Mesh) continue; 

            bool shouldRender = true;
            bool isTeamMate = AActor::AreCharactersInSameCrew(Cache::Pawn, player);
            bool isVisable = Cache::Controller->LineOfSightTo(player, Cache::cameraloc, false);

            if (!cfg.ESP.PlayerESP.teamMate && isTeamMate)
                shouldRender = false;

            if (cfg.ESP.PlayerESP.chams && shouldRender)
            {
                if (!chamMaterial)
                    chamMaterial = (UMaterial*)LoadObject(nullptr, L"/Game/Materials/Templates/Objects/MT_fig_celestial_01_a_constellation");

                if (chamMaterial)
                {
                    chamMaterial->bDisableDepthTest = true;
                    auto personMesh = player->Mesh;

                    if (personMesh)
                    {
                        int32_t numMaterials = personMesh->GetNumMaterials();

                        for (int32_t MaterialIndex = 0; MaterialIndex < numMaterials; ++MaterialIndex)
                        {
                            auto currentMaterial = personMesh->GetMaterial(MaterialIndex);

                            if (currentMaterial != chamMaterial)
                            {
                                personMesh->SetMaterial(MaterialIndex, chamMaterial);
                            }
                        }

                        personMesh->MeshComponentUpdateFlag = 0;
                        personMesh->SetRenderCustomDepth(1);
                        personMesh->BoundsScale = 10.0f;

                    }
                }
            }

            else
            {
                if (HasCham(player))
                {
                    Cache::chamCharacters.erase(std::remove(Cache::chamCharacters.begin(), Cache::chamCharacters.end(), player), Cache::chamCharacters.end());
                }
            }

            if (!shouldRender) continue;

            const FVector location = player->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.PlayerESP.maxDistance) continue;

            FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, location);
            FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);

            if (abs(delta.Yaw) >= 85.0f)
            {
                if (cfg.ESP.PlayerESP.offscreenArrows && !isTeamMate && dist <= 200.0f)
                {
                    RenderOffscreenArrow(Overlay::worldDL, delta.Yaw, displaySize, ImGui::ColorConvertFloat4ToU32(cfg.ESP.PlayerESP.arrowColor));
                }
                continue;
            }

            const FRotator rotation = player->K2_GetActorRotation();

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
            const float width = height * 0.4f;

            float topY = min(headPos.y, footPos.y);
            float bottomY = max(headPos.y, footPos.y);
            float leftX = headPos.x - (width * 0.5f);
            float rightX = headPos.x + (width * 0.5f);

            if (cfg.ESP.PlayerESP.box)
            {
                ImVec4 boxColor = cfg.ESP.PlayerESP.boxColor;
                if (cfg.ESP.PlayerESP.visablecheck && !isVisable)
                    boxColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);

                if (cfg.ESP.PlayerESP.boxFill && (cfg.ESP.PlayerESP.boxtype == 0 || cfg.ESP.PlayerESP.boxtype == 2))
                {
                    ImU32 fillCol1 = ImGui::ColorConvertFloat4ToU32(cfg.ESP.PlayerESP.boxFillColor);
                    if (cfg.ESP.PlayerESP.boxFillGradient)
                    {
                        ImU32 fillCol2 = ImGui::ColorConvertFloat4ToU32(cfg.ESP.PlayerESP.boxFillColor2);
                        Overlay::worldDL->AddRectFilledMultiColor(ImVec2(leftX, topY), ImVec2(rightX, bottomY), fillCol1, fillCol1, fillCol2, fillCol2);
                    }
                    else
                    {
                        Overlay::worldDL->AddRectFilled(ImVec2(leftX, topY), ImVec2(rightX, bottomY), fillCol1);
                    }
                }

                switch (cfg.ESP.PlayerESP.boxtype)
                {
                case 0:
                    Render2DBox(Overlay::worldDL, headPos, footPos, height, width, boxColor, cfg.ESP.PlayerESP.boxGradient, cfg.ESP.PlayerESP.boxColor2);
                    break;

                case 1:
                {
                    FVector center = (headWorld + footWorld) * 0.5f;
                    float halfHeight = (headWorld.Z - footWorld.Z) * 0.5f;
                    FVector ext = { 35.f, 35.f, halfHeight };

                    Vector2 boxMin, boxMax;
                    if (Render3DBox(Overlay::worldDL, center, ext, rotation, boxColor, Cache::cameraloc, Cache::camerarot, Cache::camerafov, &boxMin, &boxMax, false))
                    {
                        leftX = boxMin.x;
                        rightX = boxMax.x;
                        topY = boxMin.y;
                        bottomY = boxMax.y;
                    }
                    break;
                }

                case 2:
                    Render2DCornerBox(Overlay::worldDL, leftX, topY, width, height, ImGui::GetColorU32(boxColor));
                    break;

                case 3:
                {
                    FVector center = (headWorld + footWorld) * 0.5f;
                    float halfHeight = (headWorld.Z - footWorld.Z) * 0.5f;
                    FVector ext = { 35.f, 35.f, halfHeight };

                    Vector2 boxMin, boxMax;
                    if (Render3DBox(Overlay::worldDL, center, ext, rotation, boxColor, Cache::cameraloc, Cache::camerarot, Cache::camerafov, &boxMin, &boxMax, true))
                    {
                        leftX = boxMin.x;
                        rightX = boxMax.x;
                        topY = boxMin.y;
                        bottomY = boxMax.y;
                    }
                    break;
                }

                case 4:
                {
                    FVector center = (headWorld + footWorld) * 0.5f;
                    float halfHeight = (headWorld.Z - footWorld.Z) * 0.5f;

                    Vector2 boxMin, boxMax;
                    if (RenderCapsule(Overlay::worldDL, center, 35.f, halfHeight, boxColor, Cache::cameraloc, Cache::camerarot, Cache::camerafov, &boxMin, &boxMax))
                    {
                        leftX = boxMin.x;
                        rightX = boxMax.x;
                        topY = boxMin.y;
                        bottomY = boxMax.y;
                    }
                    break;
                }
                }
            }

            const float boxWidth = rightX - leftX;
            const float boxHeight = bottomY - topY;

            if (cfg.ESP.PlayerESP.bones)
            {
                FVector headBone = player->Mesh->GetBoneLocation(9);

                if (!headBone.IsZero())
                {
                    const BYTE bodyHead[] = { 4, 5, 6, 51, 7, 6, 80, 7, 8, 9 };
                    const BYTE neckHandR[] = { 80, 81, 82, 83, 84 };
                    const BYTE neckHandL[] = { 51, 52, 53, 54, 55 };
                    const BYTE bodyFootR[] = { 4, 111, 112, 113, 114 };
                    const BYTE bodyFootL[] = { 4, 106, 107, 108, 109 };

                    const std::pair<const BYTE*, const BYTE> skeleton[] = 
                    {
                        { bodyHead, 10 },
                        { neckHandR, 5 },
                        { neckHandL, 5 },
                        { bodyFootR, 5 },
                        { bodyFootL, 5 }
                    };

                    ImVec4 skeletonColor = cfg.ESP.PlayerESP.bonesColor;
                    if (cfg.ESP.PlayerESP.visablecheck && !isVisable)
                        skeletonColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
                    RenderSkeleton(Overlay::worldDL, player->Mesh, skeletonColor, skeleton, 5, Cache::cameraloc, Cache::camerarot, Cache::camerafov, cfg.ESP.PlayerESP.bonesGradient, cfg.ESP.PlayerESP.bonesColor2, headWorld.Z, footWorld.Z);
                }
            }

            if (cfg.ESP.PlayerESP.health)
            {
                if (player->HealthComponent)
                {
                    float maxHP = player->HealthComponent->MaxHealth;
                    float currentHP = player->HealthComponent->CurrentHealthInfo.Health;

                    if (maxHP > 0.f)
                    {
                        float healthPercent = clampf(currentHP / maxHP, 0.0f, 1.0f);
                        const float barSize = 3.0f;
                        const float spacing = 3.0f;

                        ImU32 healthCol = IM_COL32(0, 255, 0, 255);
                        if (cfg.ESP.PlayerESP.healthcolormode == 1)
                        {
                            if (healthPercent > 0.5f)
                            {
                                float t = (healthPercent - 0.5f) * 2.0f;
                                healthCol = IM_COL32((int)((1.0f - t) * 255.f), 255, 0, 255);
                            }
                            else if (healthPercent > 0.3f)
                            {
                                healthCol = IM_COL32(255, 255, 0, 255);
                            }
                            else
                            {
                                healthCol = IM_COL32(255, 0, 0, 255);
                            }
                        }

                        if (cfg.ESP.PlayerESP.healthstyle == 3)
                        {
                            char hpBuf[32];
                            sprintf_s(hpBuf, "%.0f HP", currentHP);
                            ImFont* font = ImGui::GetFont();
                            float fontSize = ImGui::GetFontSize() * 0.85f;
                            ImVec2 tSz = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, hpBuf);

                            ImVec2 textPos;
                            switch (cfg.ESP.PlayerESP.healthtype)
                            {
                            case 0:
                                textPos = ImVec2(leftX + (boxWidth - tSz.x) * 0.5f, bottomY + spacing);
                                break;
                            case 1:
                                textPos = ImVec2(leftX + (boxWidth - tSz.x) * 0.5f, topY - spacing - tSz.y);
                                break;
                            case 2:
                                textPos = ImVec2(rightX + spacing, topY);
                                break;
                            case 3:
                            default:
                                textPos = ImVec2(leftX - spacing - tSz.x, topY);
                                break;
                            }

                            Overlay::worldDL->AddText(font, fontSize, textPos, healthCol, hpBuf);
                        }
                        else if (cfg.ESP.PlayerESP.healthstyle == 1 || cfg.ESP.PlayerESP.healthstyle == 2)
                        {
                            const int numSegments = 10;
                            const float gap = (cfg.ESP.PlayerESP.healthstyle == 2) ? 1.5f : 0.0f;
                            const float segBarSize = 4.0f;

                            switch (cfg.ESP.PlayerESP.healthtype)
                            {
                            case 0:
                            {
                                float barX = leftX;
                                float barY = bottomY + spacing;
                                float segW = (boxWidth - (numSegments - 1) * gap) / numSegments;
                                for (int s = 0; s < numSegments; s++)
                                {
                                    float sL = barX + s * (segW + gap);
                                    float sR = sL + segW;
                                    Overlay::worldDL->AddRectFilled(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), IM_COL32(0, 0, 0, 200));
                                    if ((float)(s + 1) / numSegments <= healthPercent + 0.001f || (s == 0 && healthPercent > 0.0f))
                                        Overlay::worldDL->AddRectFilled(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), healthCol);
                                    Overlay::worldDL->AddRect(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
                                }
                                break;
                            }

                            case 1:
                            {
                                float barX = leftX;
                                float barY = topY - spacing - segBarSize;
                                float segW = (boxWidth - (numSegments - 1) * gap) / numSegments;
                                for (int s = 0; s < numSegments; s++)
                                {
                                    float sL = barX + s * (segW + gap);
                                    float sR = sL + segW;
                                    Overlay::worldDL->AddRectFilled(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), IM_COL32(0, 0, 0, 200));
                                    if ((float)(s + 1) / numSegments <= healthPercent + 0.001f || (s == 0 && healthPercent > 0.0f))
                                        Overlay::worldDL->AddRectFilled(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), healthCol);
                                    Overlay::worldDL->AddRect(ImVec2(sL, barY), ImVec2(sR, barY + segBarSize), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
                                }
                                break;
                            }

                            case 2:
                            {
                                float barX = rightX + spacing;
                                float segH = (boxHeight - (numSegments - 1) * gap) / numSegments;
                                for (int s = 0; s < numSegments; s++)
                                {
                                    float sB = bottomY - s * (segH + gap);
                                    float sT = sB - segH;
                                    Overlay::worldDL->AddRectFilled(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), IM_COL32(0, 0, 0, 200));
                                    if ((float)(s + 1) / numSegments <= healthPercent + 0.001f || (s == 0 && healthPercent > 0.0f))
                                        Overlay::worldDL->AddRectFilled(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), healthCol);
                                    Overlay::worldDL->AddRect(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
                                }
                                break;
                            }

                            case 3:
                            default:
                            {
                                float barX = leftX - spacing - segBarSize;
                                float segH = (boxHeight - (numSegments - 1) * gap) / numSegments;
                                for (int s = 0; s < numSegments; s++)
                                {
                                    float sB = bottomY - s * (segH + gap);
                                    float sT = sB - segH;
                                    Overlay::worldDL->AddRectFilled(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), IM_COL32(0, 0, 0, 200));
                                    if ((float)(s + 1) / numSegments <= healthPercent + 0.001f || (s == 0 && healthPercent > 0.0f))
                                        Overlay::worldDL->AddRectFilled(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), healthCol);
                                    Overlay::worldDL->AddRect(ImVec2(barX, sT), ImVec2(barX + segBarSize, sB), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
                                }
                                break;
                            }
                            }
                        }
                        else
                        {
                            ImVec2 bgMin, bgMax;
                            ImVec2 fillMin, fillMax;

                            switch (cfg.ESP.PlayerESP.healthtype)
                            {
                            case 0:
                            {
                                float barX = leftX;
                                float barY = bottomY + spacing;

                                bgMin = ImVec2(barX, barY);
                                bgMax = ImVec2(barX + boxWidth, barY + barSize);

                                float filledWidth = boxWidth * healthPercent;

                                fillMin = ImVec2(barX, barY);
                                fillMax = ImVec2(barX + filledWidth, barY + barSize);
                                break;
                            }

                            case 1:
                            {
                                float barX = leftX;
                                float barY = topY - spacing - barSize;

                                bgMin = ImVec2(barX, barY);
                                bgMax = ImVec2(barX + boxWidth, barY + barSize);

                                float filledWidth = boxWidth * healthPercent;

                                fillMin = ImVec2(barX, barY);
                                fillMax = ImVec2(barX + filledWidth, barY + barSize);
                                break;
                            }

                            case 2:
                            {
                                float barX = rightX + spacing;

                                bgMin = ImVec2(barX, topY);
                                bgMax = ImVec2(barX + barSize, bottomY);

                                float filledHeight = boxHeight * healthPercent;

                                fillMin = ImVec2(barX, bottomY - filledHeight);
                                fillMax = ImVec2(barX + barSize, bottomY);
                                break;
                            }

                            case 3:
                            {
                                float barX = leftX - spacing - barSize;

                                bgMin = ImVec2(barX, topY);
                                bgMax = ImVec2(barX + barSize, bottomY);

                                float filledHeight = boxHeight * healthPercent;

                                fillMin = ImVec2(barX, bottomY - filledHeight);
                                fillMax = ImVec2(barX + barSize, bottomY);
                                break;
                            }

                            default:
                                break;
                            }

                            Overlay::worldDL->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 200));
                            Overlay::worldDL->AddRectFilled(fillMin, fillMax, healthCol);
                        }
                    }
                }
            }

            if (cfg.ESP.PlayerESP.tracers && !isTeamMate)
            {
                ImVec2 playerCenter(headPos.x, (headPos.y + footPos.y) * 0.5f);
                if (cfg.ESP.PlayerESP.tracerGradient)
                {
                    const int numTracerSegs = 20;
                    ImVec2 prevPt = screenCenter;
                    for (int i = 1; i <= numTracerSegs; i++)
                    {
                        float t = (float)i / numTracerSegs;
                        ImVec2 curPt(
                            screenCenter.x + (playerCenter.x - screenCenter.x) * t,
                            screenCenter.y + (playerCenter.y - screenCenter.y) * t
                        );
                        float r = cfg.ESP.PlayerESP.tracerColor2.x + (cfg.ESP.PlayerESP.tracelineColor.x - cfg.ESP.PlayerESP.tracerColor2.x) * t;
                        float g = cfg.ESP.PlayerESP.tracerColor2.y + (cfg.ESP.PlayerESP.tracelineColor.y - cfg.ESP.PlayerESP.tracerColor2.y) * t;
                        float b = cfg.ESP.PlayerESP.tracerColor2.z + (cfg.ESP.PlayerESP.tracelineColor.z - cfg.ESP.PlayerESP.tracerColor2.z) * t;
                        float a = cfg.ESP.PlayerESP.tracerColor2.w + (cfg.ESP.PlayerESP.tracelineColor.w - cfg.ESP.PlayerESP.tracerColor2.w) * t;
                        ImU32 segCol = IM_COL32((int)(r * 255.f), (int)(g * 255.f), (int)(b * 255.f), (int)(a * 255.f));
                        Overlay::worldDL->AddLine(prevPt, curPt, segCol, 1.5f);
                        prevPt = curPt;
                    }
                }
                else
                {
                    ImU32 tracerColor = ImGui::ColorConvertFloat4ToU32(cfg.ESP.PlayerESP.tracelineColor);
                    Overlay::worldDL->AddLine(screenCenter, playerCenter, tracerColor, 1.5f);
                }
            }

            if (cfg.ESP.PlayerESP.names)
            {
                if (player->PlayerState)
                {
                    const char* name = FStringToChar(player->PlayerState->PlayerName);

                    ImU32 nameColor = isTeamMate? IM_COL32(0, 255, 0, 255): IM_COL32(255, 255, 255, 255);

                    float scale = clampf(1.2f - (dist * 0.02f), 0.6f, 1.2f) * 0.9f;

                    ImFont* font = ImGui::GetFont();
                    float fontSize = ImGui::GetFontSize() * scale;

                    ImVec2 textSize = font->CalcTextSizeA(fontSize,FLT_MAX,0.0f,name);

                    float centerX = (leftX + rightX) * 0.5f;
                    ImVec2 textPos;

                    if (cfg.ESP.PlayerESP.namestype == 0) // BOTTOM
                    {
                        textPos = ImVec2(centerX - (textSize.x * 0.5f), bottomY + 2.f);
                    }
                    else // TOP
                    {
                        textPos = ImVec2(centerX - (textSize.x * 0.5f), topY - textSize.y - 2.f);
                    }

                    ImVec2 bgMin(textPos.x - 4.f,textPos.y - 2.f);
                    ImVec2 bgMax(textPos.x + textSize.x + 4.f,textPos.y + textSize.y + 2.f);

                    Overlay::worldDL->AddRectFilled(bgMin,bgMax,IM_COL32(0, 0, 0, 102),4.f);
                    Overlay::worldDL->AddText(font,fontSize,textPos,nameColor,name);
                }
            }
        }
    }
}