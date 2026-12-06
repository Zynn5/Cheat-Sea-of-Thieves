#pragma once

#include "World.h"
#include "Module.hpp"
#include <string>
#include <vector>
#include <chrono>

namespace Features
{
    class ClothesSkins : public Xore::Module
    {
    public:
        ClothesSkins();
       
        void OnExecute(float deltaTime) override;

        bool CanExecute() override;
        void Tick() override;

        static void OnApply(int category, int index);
        static void OnReset(int category);
        static void OnRestore();

        struct ClothingSkinItem
        {
            std::string DisplayName;
            std::wstring AssetPath;
            std::string IconPath;
        };

        struct ClothingCategoryData
        {
            std::string CategoryName;
            bool (*Detector)(UClass*);
            std::vector<ClothingSkinItem> Skins;
            int CurrentSkinIndex = 0;
            bool NeedApply = false;
            bool NeedReset = false;
            UClass* OriginalClass = nullptr;
            UClass* AppliedClass  = nullptr;
            int SlotIndex = -1;
        };

        inline static std::vector<ClothingCategoryData> ClothingCategories;

    private:
        inline static void* oldWorld = nullptr;
        inline static void* oldGame  = nullptr;
        inline static bool  s_WaitingForTimer    = false;
        inline static bool  s_WaitingForMovement = false;
        inline static std::chrono::steady_clock::time_point s_SpawnTime;
    };
}
