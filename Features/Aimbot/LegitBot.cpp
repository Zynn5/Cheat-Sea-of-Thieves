#include "LegitBot.h"
#include "Includes.h"

namespace Features
{
    LegitBot::LegitBot(): Xore::Module("LegitBot") {}

    void LegitBot::OnExecute(float DeltaTime)
    {
        Tick();
    }

    bool LegitBot::CanExecute()
    {
        if (IsPlaying() && cfg.Aimbot.legitbot && PlayersExist() && Xore::Probe::Alive(Cache::Pawn) && 
            !Attached() && WeaponReady() && isDefaultWeapon() && Cache::Weapon->IsA(AProjectileWeapon::StaticClass())) return 1;

        return 0;
    }

    bool LegitBot::isAiming()
    {
        if (WeaponReady() && isDefaultWeapon())
        {
            if (Cache::Weapon->State == EProjectileWeaponState::Aiming && Xore::Focus::Core().IsKeyHeld(GetKey("RMB")))
            {
                return 1;
            }
        }

        return 0;
    }

    void LegitBot::Tick()
    {
        const float triggerFov = 1.2f; // 1.2 its rly fine.

        const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        const Vector2 crosshair(displaySize.x * 0.5f, displaySize.y * 0.5f);

        for (auto player : Cache::Players)
        {
            if (!player) continue;
            if (player == Cache::Pawn) continue;
            if (!player->IsA(AAthenaPlayerCharacter::StaticClass())) continue;
            if (player->IsDead()) continue;
            if (AActor::AreCharactersInSameCrew(Cache::Pawn, player)) continue;

            FVector loc = player->K2_GetActorLocation();
            const float dist = Cache::location.DistTo(loc);

            if (dist < 50.f)
                continue;

            const FVector predictedPos = WeaponsMath::PredictAimPoint(loc, player);

            FVector feet = predictedPos;
            FVector head = predictedPos;
            head.Z += 90.f;

            Vector2 headScreen, feetScreen;
            if (!WorldToScreen({ head.X, head.Y, head.Z }, &headScreen, Cache::cameraloc, Cache::camerarot, Cache::camerafov) ||
                !WorldToScreen({ feet.X, feet.Y, feet.Z }, &feetScreen, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            const float height       = abs(headScreen.y - feetScreen.y);
            const float width        = height * 0.02f;
            const float targetScaleX = height * 0.06f;


            FVector visiblePoints[55];
            const int visibleCount = WeaponsMath::FindAllVisiblePoints(predictedPos, Cache::cameraloc, visiblePoints, 55, targetScaleX);
            const bool isVisible   = visibleCount > 0;

            const FVector& basePoint = isVisible ? visiblePoints[0] : predictedPos;

            Vector2 screenPos;
            if (!WorldToScreen({ basePoint.X, basePoint.Y, basePoint.Z }, &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            const ImVec2 center(screenPos.x, screenPos.y);
            const ImColor color = isVisible ? ImColor(0, 255, 0, 255) : ImColor(255, 0, 0, 255);

            Overlay::worldDL->AddCircleFilled(center, 4.0f, color, 16);

            if (LegitBot::isAiming() && isVisible)
            {
                for (int i = 0; i < visibleCount; ++i)
                {
                    Vector2 ptScreen;
                    if (!WorldToScreen({ visiblePoints[i].X, visiblePoints[i].Y, visiblePoints[i].Z }, &ptScreen, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                        continue;

                    const float dx = ptScreen.x - crosshair.x;
                    const float dy = ptScreen.y - crosshair.y;
                    const float d  = sqrtf(dx * dx + dy * dy);

                    if (d <= targetScaleX * triggerFov)
                    {
                        Cache::Pawn->UseItem(UPrimaryItemUsePressedNotificationInputId::StaticClass());
                        break;
                    }
                }
            }
        }
    }
}