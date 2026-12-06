#include "SkinChanger.h"
#include "Includes.h"

namespace Features
{
	SkinChanger::SkinChanger(): Xore::Module("SkinChanger") {}

	void SkinChanger::OnExecute(float DeltaTime)
	{
		Tick();
	}


	void SkinChanger::OnApply(int weaponCategory, int index)
	{
		if (weaponCategory >= 0 && weaponCategory < (int)WeaponCategories.size())
		{
			auto& cat = WeaponCategories[weaponCategory];
			if (index >= 0 && index < (int)cat.Skins.size() && cat.CurrentSkinIndex != index)
			{
				cat.CurrentSkinIndex = index;
				cat.NeedApply = true;
			}
		}
	}

	void SkinChanger::OnReset(int weaponCategory)
	{
		if (weaponCategory >= 0 && weaponCategory < (int)WeaponCategories.size())
		{
			auto& cat = WeaponCategories[weaponCategory];
			if (cat.CurrentSkinIndex != 0)
			{
				cat.CurrentSkinIndex = 0;
				if (IsPlaying())
				{
					cat.NeedReset = true;
				}
			}
		}
	}

	bool SkinChanger::CanExecute()
	{
		return IsPlaying() && Cache::Pawn;
	}

	void SkinChanger::OnRestore()
	{
		if (Cache::oldPawn != Cache::Pawn || Cache::oldController != Cache::Controller)
		{
			Cache::oldController = Cache::Controller;
			Cache::oldPawn = Cache::Pawn;

			for (auto& cat : WeaponCategories)
			{
				if (cat.CurrentSkinIndex >= 1)
					cat.NeedApply = true;
			}
		}

		if (WeaponReady() && Cache::Weapon->IsA(AProjectileWeapon::StaticClass()))
		{
			auto item = (AWieldableItem*)Cache::Weapon;
			auto firstPersonMesh = (USkinnedMeshComponent*)item->FirstPersonMesh;
			if (!firstPersonMesh) return;

			for (auto& cat : WeaponCategories)
			{
				if (cat.isCurrentWeapon && cat.isCurrentWeapon() && cat.CurrentSkinIndex >= 1)
				{
					cat.CurrentFirstMesh = firstPersonMesh;
					if (cat.OldFirstMesh != cat.CurrentFirstMesh)
					{
						cat.OldFirstMesh = cat.CurrentFirstMesh;
						cat.NeedApply = true;
						return;
					}
				}
			}
		}
	}

	void SkinChanger::Tick()
	{
		OnRestore();

		if (!WeaponReady() || !WeaponTag())
			return;

		auto firstPersonMesh = (USkinnedMeshComponent*)Cache::Weapon->FirstPersonMesh;
		if (!firstPersonMesh) return;

		for (auto& cat : WeaponCategories)
		{
			if (!cat.isCurrentWeapon || !cat.isCurrentWeapon())
				continue;

			if (cat.CurrentSkinIndex >= 1 && cat.NeedApply)
			{
				cat.NeedApply = false;
				if (cat.CurrentSkinIndex < (int)cat.Skins.size())
				{
					auto& skin = cat.Skins[cat.CurrentSkinIndex];

					if (!skin.MeshPath.empty())
					{
						if (!cat.CachedMesh)
							cat.CachedMesh = (USkeletalMesh*)LoadObject(nullptr, skin.MeshPath.c_str());

						if (cat.CachedMesh)
						{
							if (!cat.CachedMesh->IsRooted()) cat.CachedMesh->AddToRoot();
							firstPersonMesh->SetSkeletalMesh(cat.CachedMesh);
							cat.CachedMesh = nullptr;
						}
					}

					if (!skin.MaterialPath.empty())
					{
						if (!cat.CachedMaterial)
							cat.CachedMaterial = (UMaterialInterface*)LoadObject(nullptr, skin.MaterialPath.c_str());

						if (cat.CachedMaterial)
						{
							if (!cat.CachedMaterial->IsRooted()) cat.CachedMaterial->AddToRoot();
							firstPersonMesh->SetMaterial(0, cat.CachedMaterial);
							cat.CachedMaterial = nullptr;
						}
					}
					else
					{
						firstPersonMesh->SetMaterial(0, nullptr);
					}
				}
			}
			else if (cat.CurrentSkinIndex == 0 && cat.NeedReset)
			{
				auto thirdPerson = (USkinnedMeshComponent*)Cache::Weapon->ThirdPersonMesh;
				if (thirdPerson)
				{
					if (thirdPerson->SkeletalMesh)
					{
						firstPersonMesh->SetStaticMesh(thirdPerson->SkeletalMesh);
					}
					
					firstPersonMesh->ResetDefaultMaterials();
				}
				cat.NeedReset = false;
			}
		}
	}
}