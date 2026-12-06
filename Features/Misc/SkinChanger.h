#pragma once

#include "World.h"
#include "Module.hpp"
#include <string>
#include <vector>

namespace Features
{
	class SkinChanger : public Xore::Module
	{
	public:
		SkinChanger();
		void OnExecute(float deltaTime) override;

		static void OnApply(int weaponCategory, int index);
		static void OnReset(int weaponCategory);
		static void OnRestore();
		bool CanExecute() override;
		void Tick() override;

		struct SkinItem
		{
			std::string DisplayName;
			std::wstring MeshPath;
			std::wstring MaterialPath;
			std::string IconPath;
		};

		struct WeaponCategoryData
		{
			std::string CategoryName;
			bool (*isCurrentWeapon)();
			std::vector<SkinItem> Skins;
			int CurrentSkinIndex = 0;
			bool NeedApply = false;
			bool NeedReset = false;
			USkinnedMeshComponent* CurrentFirstMesh = nullptr;
			USkinnedMeshComponent* OldFirstMesh = nullptr;
			USkeletalMesh* CachedMesh = nullptr;
			UMaterialInterface* CachedMaterial = nullptr;
		};

		inline static std::vector<WeaponCategoryData> WeaponCategories;
	};
}