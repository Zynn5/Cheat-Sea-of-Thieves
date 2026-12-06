#include "Fov.h"
#include "Includes.h"
#include "Hook/SetTargetFov.h"

namespace Features
{
	Fov::Fov(): Xore::Module("Fov") {}

	void Fov::OnExecute(float DeltaTime)
	{
		Tick();
	}

	void Fov::OnChange()
	{
		if (cfg.View.enableFov)
		{
			Flags::putfov = 1;
		}

		else
		{
			Flags::resetfov = 1;
		}
	}

	bool Fov::CanExecute()
	{
		if (IsPlaying() && Cache::Pawn)
			return 1;

		return 0;
	}

	void Fov::DirectSetFOV(float fov)
	{
		Cache::Pawn->GetFovHandler()->SetFOV(FFOVHandler::CalculateScaledFOV(fov));
	}

	void Fov::Tick()
	{
		if (Flags::resetfov)
		{
			Cache::Pawn->SetTargetFov(90.f);
			Flags::resetfov = 0;
		}

		if (Flags::putfov)
		{
			Cache::Pawn->SetTargetFov(cfg.View.baseFov);
			Flags::putfov = 0;
		}

		if (cfg.View.enableFov && !cfg.View.staticFov && !cfg.View.perfmode)
		{
			Cache::TargetFov = Cache::Pawn->GetTargetFov();

			if ((Cache::TargetFov == 78.f || Cache::TargetFov == 73.f || Cache::TargetFov == 67.f) && !Attached())
			{
				Cache::Pawn->SetTargetFov(cfg.View.baseFov);
			}

			else if (Cache::TargetFov == 90.5f)
			{
				Cache::Pawn->SetTargetFov(cfg.View.sprintFov);
			}

			else if (Cache::TargetFov == 70.f)
			{
				Cache::Pawn->SetTargetFov(cfg.View.blunderFov);
			}

			else if (Cache::TargetFov == 60.f)
			{
				Cache::Pawn->SetTargetFov(cfg.View.pistolFov);
			}

			else if (Cache::TargetFov == 30.f)
			{
				Cache::Pawn->SetTargetFov(cfg.View.sniperFov);
			}

			else if (AttachedIsCannon())
			{
				Cache::Pawn->SetTargetFov(cfg.View.cannonFov);
			}

			else if (AttachedIsWheel())
			{
				Cache::Pawn->SetTargetFov(cfg.View.wheelFov);
			}

			else if (AttachedIsMap())
			{
				Cache::Pawn->SetTargetFov(cfg.View.mapFov);
			}

			else if (AttachedIsSail() || AttachedIsCapstan() || AttachedIsLadder())
			{
				Cache::Pawn->SetTargetFov(cfg.View.baseFov);
			}
		}
		else if (cfg.View.enableFov && !cfg.View.staticFov && cfg.View.perfmode)
		{
			if (FFOVHandler* handler = Cache::Pawn ? Cache::Pawn->GetFovHandler() : nullptr)
			{
				if (Game::SetTargetFov::Original)
				{
					if (AttachedIsCannon())
					{
						Game::SetTargetFov::Original(handler, FFOVHandler::CalculateScaledFOV(cfg.View.cannonFov, 90));
					}
					else if (AttachedIsWheel())
					{
						Game::SetTargetFov::Original(handler, FFOVHandler::CalculateScaledFOV(cfg.View.wheelFov, 90));
					}
					else if (AttachedIsMap())
					{
						Game::SetTargetFov::Original(handler, FFOVHandler::CalculateScaledFOV(cfg.View.mapFov, 90));
					}
					else
					{
						float currentTargetFOV = handler->TargetFOV;

						bool isZooming = (currentTargetFOV == 90.5f || currentTargetFOV == 70.f || currentTargetFOV == 60.f || currentTargetFOV == 30.f ||
							(SavedSprintFov > 0.f && currentTargetFOV == SavedSprintFov) ||
							(SavedBlunderFov > 0.f && currentTargetFOV == SavedBlunderFov) ||
							(SavedPistolFov > 0.f && currentTargetFOV == SavedPistolFov) ||
							(SavedSniperFov > 0.f && currentTargetFOV == SavedSniperFov));

						if (!isZooming)
						{
							Game::SetTargetFov::Original(handler, FFOVHandler::CalculateScaledFOV(cfg.View.baseFov, 90));
						}
					}
				}
			}
		}

		if (Flags::disablestaticfov)
		{
			Cache::CameraManager->SetFOV(Cache::StaticFov);
			Flags::savedstaticfov = 0;
			Flags::disablestaticfov = 0;
			return;
		}

		if (cfg.View.enableFov && cfg.View.staticFov)
		{
			if (!Flags::savedstaticfov)
			{
				Cache::StaticFov = Cache::CameraManager->ReadFOV();
				Flags::savedstaticfov = 1;
			}

			Cache::CameraManager->SetFOV(cfg.View.baseFov);
		}
	}

	void Fov::OnCall(void* FOVHandler, float& TargetFOV)
	{
		if (IsPlaying() && cfg.View.enableFov && cfg.View.perfmode)
		{
			if (TargetFOV == 90.5f)
			{
				TargetFOV = FFOVHandler::CalculateScaledFOV(cfg.View.sprintFov, 90);
				SavedSprintFov = TargetFOV;
			}
			else if (TargetFOV == 70.f)
			{
				TargetFOV = FFOVHandler::CalculateScaledFOV(cfg.View.blunderFov, 90);
				SavedBlunderFov = TargetFOV;
			}
			else if (TargetFOV == 60.f)
			{
				TargetFOV = FFOVHandler::CalculateScaledFOV(cfg.View.pistolFov, 90);
				SavedPistolFov = TargetFOV;
			}
			else if (TargetFOV == 30.f)
			{
				TargetFOV = FFOVHandler::CalculateScaledFOV(cfg.View.sniperFov, 90);
				SavedSniperFov = TargetFOV;
			}
		}
	}
}