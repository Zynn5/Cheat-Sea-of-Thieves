#include "PlayerAimbot.h"
#include "Includes.h"

namespace Features
{
	PlayerAimbot::PlayerAimbot(): Xore::Module("PlayerAimbot") {}

	void PlayerAimbot::OnExecute(float DeltaTime)
	{
		Tick();
	}

	bool PlayerAimbot::CanExecute()
	{
		if (IsPlaying() && cfg.Aimbot.PlayerAimbot.enable && PlayersExist() && Cache::Controller && Xore::Probe::Alive(Cache::Pawn) &&
			!Attached() && WeaponReady() && isDefaultWeapon() && Cache::Weapon->IsA(AProjectileWeapon::StaticClass())) return 1;

		return 0;
	}

	bool PlayerAimbot::isAiming()
	{
		if (WeaponReady() && (isSniper() || isBlunder() || isPistol()))
		{
			if (Xore::Focus::Core().IsKeyHeld(GetKey("RMB")))
			{
				return 1;
			}
		}

		return 0;
	}

	AActor* PlayerAimbot::GetBestTarget()
	{
		AActor* bestTarget = nullptr;
		float bestScore = FLT_MAX;
		FVector bestTargetAimLoc(0, 0, 0);
		bool bestIsVisible = false;

		for (auto player : Cache::Players)
		{
			if (!player) continue;
			if (player == Cache::Pawn) continue;
			if (!player->IsA(AAthenaPlayerCharacter::StaticClass())) continue;
			if (player->IsDead()) continue;
			if (AActor::AreCharactersInSameCrew(Cache::Pawn, player)) continue;

			FVector candidateAimLoc(0, 0, 0);
			bool candidateVisible = false;

			if (cfg.Aimbot.PlayerAimbot.targetBoneMode == 1) // DetectSocket
			{
				FVector actorLoc = player->K2_GetActorLocation();
				FVector predictedPos = WeaponsMath::PredictAimPoint(actorLoc, player);

				FVector visiblePoints[55];
				int visibleCount = WeaponsMath::FindAllVisiblePoints(predictedPos, Cache::cameraloc, visiblePoints, 55, 20.0f);

				if (visibleCount > 0)
				{
					candidateAimLoc = visiblePoints[0];
					candidateVisible = true;
				}
				else
				{
					if (cfg.Aimbot.PlayerAimbot.visableOnly)
						continue;

					candidateAimLoc = predictedPos;
					candidateVisible = false;
				}
			}
			else // AimSocket 
			{
				FVector rawLoc = GetSocketLocation(player);
				candidateAimLoc = WeaponsMath::PredictAimPoint(rawLoc, player);
				candidateVisible = Cache::Controller->LineOfSightTo(player, Cache::cameraloc, false);

				if (cfg.Aimbot.PlayerAimbot.visableOnly && !candidateVisible)
					continue;
			}

			float dist = Cache::location.DistTo(candidateAimLoc);
			float maxRange = Cache::Weapon ? Cache::Weapon->WeaponParameters.ProjectileMaximumRange : 9999.f;

			if (dist > maxRange * 2.f) continue;

			FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, candidateAimLoc);
			FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);

			float fovDist = sqrtf(delta.Yaw * delta.Yaw + delta.Pitch * delta.Pitch);

			if (fovDist > cfg.Aimbot.PlayerAimbot.fov) continue;

			if (fovDist < bestScore)
			{
				bestScore = fovDist;
				bestTarget = player;
				bestTargetAimLoc = candidateAimLoc;
				bestIsVisible = candidateVisible;
			}
		}

		if (bestTarget)
		{
			targetLoc = bestTargetAimLoc;
			isVisable = bestIsVisible;
		}

		return bestTarget;
	}

	void PlayerAimbot::DrawFovCircle()
	{
		if (!cfg.Aimbot.PlayerAimbot.drawFovCircle) return;

		ImVec2 screenSize = ImGui::GetIO().DisplaySize;
		ImVec2 center(screenSize.x * 0.5f, screenSize.y * 0.5f);

		float aimFov = cfg.Aimbot.PlayerAimbot.fov;
		float camFov = Cache::camerafov;

		float aimFovRad = aimFov * (3.14159265f / 180.f);
		float camFovRad = camFov * (3.14159265f / 180.f);

		float radius = (screenSize.x * 0.5f) * tanf(aimFovRad * 0.5f) / tanf(camFovRad * 0.5f);

		Overlay::worldDL->AddCircle(center, radius, IM_COL32(255, 255, 255, 200), 64, 1.5f);
	}

	FVector PlayerAimbot::GetSocketLocation(AActor* player)
	{
		if (!player)
			return FVector(0, 0, 0);

		FVector location = player->K2_GetActorLocation();

		switch (cfg.Aimbot.PlayerAimbot.targetBone)
		{
		case 0: // Head
			location.Z += 75.0f;
			break;

		case 1: // Spine
			location.Z += 45.0f;
			break;

		case 2: // Hips
			location.Z += 30.0f;
			break;

		case 3: // Legs
			location.Z -= 25.0f;
			break;

		default:
			break;
		}

		return location;
	}

	void PlayerAimbot::Tick()
	{
		PlayerAimbot::DrawFovCircle();

		if (!PlayerAimbot::isAiming())
		{
			silentTarget = nullptr;
			return;
		}

		AActor* target = GetBestTarget();
		if (!target)
		{
			silentTarget = nullptr;
			return;
		}

		silentTarget = target;

		if (cfg.Aimbot.PlayerAimbot.type == 0) // Regular
		{
			FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, targetLoc);
			FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);

			float smoothVal = cfg.Aimbot.PlayerAimbot.smooth;
			float yaw = (smoothVal <= 1.0f) ? delta.Yaw : delta.Yaw / smoothVal;
			float pitch = (smoothVal <= 1.0f) ? -delta.Pitch : -delta.Pitch / smoothVal;

			Cache::Pawn->AddControllerYawInput(yaw);
			Cache::Pawn->AddControllerPitchInput(pitch);
		}
		else if (cfg.Aimbot.PlayerAimbot.type == 1) // Silent
		{
			if (silentTarget && !silentTarget->IsDead())
			{
				FVector startLoc = Cache::cameraloc;
				bool isBehindWall = !WeaponsMath::PerformLineTraceVisibility(startLoc, targetLoc);

				if (isBehindWall)
				{
					bool canFire = false;

					if (!cfg.Aimbot.PlayerAimbot.magicbullet)
					{
						canFire = WeaponsMath::PerformLineTraceVisibility(startLoc, targetLoc);
					}
					else
					{
						FVector deltaToTarget = targetLoc - startLoc;
						float distance = deltaToTarget.Size();

						if (distance >= 10.f)
						{
							FVector worldNewStart;
							if (distance > 299.f)
							{
								FVector BestFireLoc = FindBestLineOfSightFireLocation(silentTarget, Cache::cameraloc, 299.f);
								if (!BestFireLoc.IsZero()) { worldNewStart = BestFireLoc; }
								else { worldNewStart = startLoc + deltaToTarget.unit() * 299.f; }
							}
							else
							{
								float moveDist = distance - 10.f;
								if (moveDist < 0.f) moveDist = 0.f;
								worldNewStart = startLoc + deltaToTarget.unit() * moveDist;
							}

							canFire = WeaponsMath::PerformLineTraceVisibility(worldNewStart, targetLoc);
						}
					}

					if (canFire)
					{
						Vector2 screenPos;
						if (WorldToScreen({ targetLoc.X, targetLoc.Y, targetLoc.Z }, &screenPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
						{
							FVector head = targetLoc;
							head.Z += 90.f;

							Vector2 headScreen;
							float radius = 4.0f;
							if (WorldToScreen({ head.X, head.Y, head.Z }, &headScreen, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
							{
								const float height = abs(headScreen.y - screenPos.y);
								radius = height * 0.06f;
								if (radius < 2.0f) radius = 2.0f;
							}

							Overlay::worldDL->AddRectFilled(ImVec2(screenPos.x - radius, screenPos.y - radius), ImVec2(screenPos.x + radius, screenPos.y + radius), IM_COL32(0, 0, 255, 255));
						}
					}
				}
			}
		}
	}

	void PlayerAimbot::OnBuildFireCall(AProjectileWeapon* Weapon, FFireRequest* OutRequest, AActor* Instigator, FProjectileAim* ProjectileAim)
	{
		Flags::canDrawLineTrace = true;

		if (!IsPlaying()) return;
		if (!cfg.Aimbot.PlayerAimbot.enable || cfg.Aimbot.PlayerAimbot.type != 1) return;
		if (!ProjectileAim || !Cache::Controller) return;

		if (!silentTarget || silentTarget->IsDead())
		{
			silentTarget = nullptr;
			return;
		}

		FVector start = ProjectileAim->AimPosition;
		FVector worldStart = start;

		if (ProjectileAim->AimBase) { worldStart = ProjectileAim->AimBaseTransform.TransformPosition(start); }
		FVector originalWorldStart = worldStart;

		if (!cfg.Aimbot.PlayerAimbot.magicbullet)
		{
			if (!WeaponsMath::PerformLineTraceVisibility(worldStart, targetLoc))
				return;
		}
		else
		{
			FVector deltaToTarget = targetLoc - worldStart;
			float distance = deltaToTarget.Size();

			if (distance < 10.f) return;

			FVector worldNewStart;

			if (distance > 299.f)
			{
				FVector BestFireLoc = FindBestLineOfSightFireLocation(silentTarget, Cache::cameraloc, 299.f);
				if (!BestFireLoc.IsZero()) { worldNewStart = BestFireLoc; }
				else { worldNewStart = worldStart + deltaToTarget.unit() * 299.f; }
			}
			else
			{
				float moveDist = distance - 10.f;
				if (moveDist < 0.f) moveDist = 0.f;

				worldNewStart = worldStart + deltaToTarget.unit() * moveDist;
			}

			if (!WeaponsMath::PerformLineTraceVisibility(worldNewStart, targetLoc))
				return;

			if (ProjectileAim->AimBase) { ProjectileAim->AimPosition = ProjectileAim->AimBaseTransform.InverseTransformPosition(worldNewStart); }
			else { ProjectileAim->AimPosition = worldNewStart; }
			worldStart = worldNewStart;

			if (Cache::CameraManager)
			{
				FMinimalViewInfo& pov = Cache::CameraManager->CameraCache.POV;
				s_savedCamRot = pov.Rotation;

				FVector dirToTarget = (targetLoc - originalWorldStart).unit();
				FRotator lookRot;
				lookRot.Pitch = -asinf(dirToTarget.Z) * (180.f / PI);
				lookRot.Yaw   = atan2f(dirToTarget.Y, dirToTarget.X) * (180.f / PI);
				lookRot.Roll  = 0.f;

				pov.Rotation    = lookRot;
				s_camRotPatched = true;
			}
		}

		FVector delta = targetLoc - worldStart;
		FVector dir = delta.unit();

		if (dir.IsZero()) { dir = (targetLoc - originalWorldStart).unit(); }

		if (cfg.Misc.drawtracelines && Cache::Weapon)
		{
			Flags::canDrawLineTrace = false;

			float WeaponRange = Cache::Weapon->WeaponParameters.ProjectileMaximumRange;
			FVector end = worldStart + dir * WeaponRange;
			UKismetSystemLibrary::DrawDebugLine((UObject*)Cache::World, worldStart, end, cfg.Misc.tracelineColor, 5.f, 2.f);
		}

		if (ProjectileAim->AimBase) { dir = ProjectileAim->AimBaseTransform.InverseTransformVector(dir); }

		ProjectileAim->AimDirection = dir;
	}

	void PlayerAimbot::OnCall(FSerialisedRpc* RPC)
	{
		if (!cfg.Aimbot.PlayerAimbot.enable || cfg.Aimbot.PlayerAimbot.type != 1)
			return;

		if (RPC->ContentsType == FFireWeaponOnServerRpc::StaticStruct())
		{
			if (s_camRotPatched && Cache::CameraManager)
			{
				Cache::CameraManager->CameraCache.POV.Rotation = s_savedCamRot;
				s_camRotPatched = false;
			}
		}
	}
}