#include "Weapon.h"
#include "Includes.h"

namespace Features
{
	Weapon::Weapon(): Xore::Module("Weapon") {}

	void Weapon::OnExecute(float DeltaTime)
	{
		Tick();
	}

	void Weapon::OnDiscard(float DeltaTime) {}

	bool Weapon::CanExecute()
	{
		if (IsPlaying() && Cache::Pawn && WeaponReady() && Cache::GameState->ProjectileCooldownService &&
			Cache::GameState->ProjectileCooldownService->ProjectileCooldownSettings && Cache::Weapon->IsA(AProjectileWeapon::StaticClass())) return 1;

		return 0;
	}

	void Weapon::Tick()
	{
		if (isDefaultWeapon())
		{
			if (Cache::Weapon != Cache::OldWeapon)
			{
				Cache::DefaultBlunderParams.saved = false;
				Cache::DefaultSniperParams.saved  = false;
				Cache::DefaultPistolParams.saved  = false;
				Cache::OldWeapon = Cache::Weapon;
			}

			Cache::FWeaponDefaults& def = isSniper() ? Cache::DefaultSniperParams : isPistol() ? Cache::DefaultPistolParams : Cache::DefaultBlunderParams;

			Cache::Weapon->WeaponParameters.EquipDuration = cfg.Misc.quickswap
				? cfg.Misc.swaptime
				: def.saved ? def.EquipDuration : Cache::Weapon->WeaponParameters.EquipDuration;

			Cache::GameState->ProjectileCooldownService->ProjectileCooldownSettings->ProjectileCooldownTime =
				cfg.Misc.fastshot ? 0.000001f : def.saved ? def.ProjectileCooldownTime : 0.65f;

			Cache::Weapon->WeaponParameters.RecoilDuration =
				cfg.Misc.fastreload ? 0.000001f : def.saved ? def.RecoilDuration : 0.6f;

			Cache::Weapon->WeaponParameters.IntoAimingDuration =
				cfg.Misc.fastscope ? cfg.Misc.scopetime : def.saved ? def.IntoAimingDuration : 0.2f;

			Cache::Weapon->WeaponParameters.AmmoParams.Color =
				cfg.Misc.coloredbullets ? cfg.Misc.bulletcolor : def.saved ? def.AmmoColor : FLinearColor{ 1.1f, 0.806668f, 0.33f, 1.0f };

			if (cfg.Misc.drawtracelines)
			{
				s_CanDraw = (!Flags::canDrawLineTrace && cfg.Aimbot.PlayerAimbot.type != 1) || (Flags::canDrawLineTrace && cfg.Aimbot.PlayerAimbot.type == 1);

				if (s_DidShot && s_CanDraw)
				{
					s_DidShot = false;

					FVector end = Cache::cameraloc + MathUtils::RotatorToVector(Cache::camerarot) * Cache::Weapon->WeaponParameters.ProjectileMaximumRange;

					UKismetSystemLibrary::DrawDebugLine((UObject*)Cache::World,Cache::cameraloc,end,cfg.Misc.tracelineColor,5.f,2.f);
				}
			}

			else
			{
				s_CanDraw = false;
			}
		}

		if (isSniper())
		{
			Cache::FWeaponDefaults& def = Cache::DefaultSniperParams;

			Cache::Weapon->WeaponParameters.SecondsUntilZoomStarts =
				cfg.Misc.fastzoom ? 0.000001f : def.SecondsUntilZoomStarts;

			if (cfg.Misc.nospread)
			{
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.ProjectileDistributionMaxAngle = 0.000001f;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.ProjectileDistributionMaxAngle      = 0.000001f;
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.InaccuracySeed               = 0;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.InaccuracySeed                     = 0;
				Cache::Weapon->WeaponParameters.ProjectileDistributionMaxAngle                                  = 0.000001f;
				Cache::Weapon->WeaponParameters.InaccuracySeed                                                  = 0;
			}
			else
			{
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.ProjectileDistributionMaxAngle = def.AimDownSightsMaxAngle;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.ProjectileDistributionMaxAngle       = def.HipFireMaxAngle;
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.InaccuracySeed                = def.AimDownSightsInaccuracy;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.InaccuracySeed                      = def.HipFireInaccuracy;
				Cache::Weapon->WeaponParameters.ProjectileDistributionMaxAngle                                   = def.ProjectileMaxAngle;
				Cache::Weapon->WeaponParameters.InaccuracySeed                                                   = def.ProjectileInaccuracy;
			}
		}

		if (isPistol())
		{
			Cache::FWeaponDefaults& def = Cache::DefaultPistolParams;

			if (cfg.Misc.nospread)
			{
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.ProjectileDistributionMaxAngle = 0.000001f;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.ProjectileDistributionMaxAngle      = 0.000001f;
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.InaccuracySeed               = 0;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.InaccuracySeed                     = 0;
				Cache::Weapon->WeaponParameters.ProjectileDistributionMaxAngle                                  = 0.000001f;
				Cache::Weapon->WeaponParameters.InaccuracySeed                                                  = 0;
			}
			else
			{
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.ProjectileDistributionMaxAngle = def.AimDownSightsMaxAngle;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.ProjectileDistributionMaxAngle       = def.HipFireMaxAngle;
				Cache::Weapon->WeaponParameters.AimDownSightsProjectileShotParams.InaccuracySeed                = def.AimDownSightsInaccuracy;
				Cache::Weapon->WeaponParameters.HipFireProjectileShotParams.InaccuracySeed                      = def.HipFireInaccuracy;
				Cache::Weapon->WeaponParameters.ProjectileDistributionMaxAngle                                   = def.ProjectileMaxAngle;
				Cache::Weapon->WeaponParameters.InaccuracySeed                                                   = def.ProjectileInaccuracy;
			}
		}
	}

	void Weapon::OnCall(FSerialisedRpc* RPC)
	{
		if (RPC->ContentsType == FFireWeaponOnServerRpc::StaticStruct() && s_CanDraw)
		{
			s_DidShot = true;
		}
	}
}