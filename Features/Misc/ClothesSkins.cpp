#include "ClothesSkins.h"
#include "Includes.h"

namespace Features
{
    ClothesSkins::ClothesSkins(): Xore::Module("ClothesSkins") {}

    void ClothesSkins::OnExecute(float DeltaTime)
    {
        Tick();
    }

    bool ClothesSkins::CanExecute()
    {
        return IsPlaying() && Xore::Probe::Alive(Cache::Pawn);
    }

    void ClothesSkins::OnApply(int category, int index)
    {
        if (category < 0 || category >= (int)ClothingCategories.size()) return;
        auto& cat = ClothingCategories[category];
        if (index < 0 || index >= (int)cat.Skins.size()) return;
        cat.CurrentSkinIndex = index;
        cat.NeedApply = true;
    }

    void ClothesSkins::OnReset(int category)
    {
        if (category < 0 || category >= (int)ClothingCategories.size()) return;
        auto& cat = ClothingCategories[category];
        if (cat.CurrentSkinIndex != 0)
        {
            cat.CurrentSkinIndex = 0;
            if (IsPlaying())
                cat.NeedReset = true;
        }
    }

    void ClothesSkins::OnRestore()
    {

        static void* s_LastPawn = nullptr;
        static bool s_WasDead = false;
        static bool s_WaitingTimer = false;
        static std::chrono::steady_clock::time_point s_TimerStart{};

        const bool isDead = Cache::Pawn->IsDead();

        if (isDead)
        {
            s_WasDead = true;
            s_WaitingTimer = false;
            return;
        }

        const bool pawnChanged = (s_LastPawn != Cache::Pawn);
        const bool justRespawned = (s_WasDead && !isDead);

        if (pawnChanged || justRespawned)
        {
            s_LastPawn = Cache::Pawn;
            s_WasDead = false;
            s_WaitingTimer = true;
            s_TimerStart = std::chrono::steady_clock::now();
            return;
        }

        if (s_WaitingTimer)
        {
            float elapsed = std::chrono::duration<float>(std::chrono::steady_clock::now() - s_TimerStart).count();
            if (elapsed < 3.0f)
                return;

            s_WaitingTimer = false;

            for (auto& cat : ClothingCategories)
            {
                if (cat.CurrentSkinIndex >= 1)
                    cat.NeedApply = true;
            }
        }
    }

    void ClothesSkins::Tick()
    {
        OnRestore();

        if (s_WaitingForTimer || s_WaitingForMovement) return;

        auto* comp = Cache::Pawn->GetClothingLoadoutComponent();
        if (!comp) return;

        auto& items = comp->LoadoutContainer.Loadout.Items;
        if (!items.Data) return;

        for (auto& cat : ClothingCategories)
        {
            if (cat.CurrentSkinIndex >= 1 && cat.NeedApply)
            {
                cat.NeedApply = false;
                if (cat.CurrentSkinIndex >= (int)cat.Skins.size()) continue;

                auto& assetPath = cat.Skins[cat.CurrentSkinIndex].AssetPath;
                if (assetPath.empty() || !StaticLoader::LoadStaticObject) continue;

                auto clothingClass = (UClass*)StaticLoader::LoadStaticObject(nullptr, nullptr, assetPath.c_str(), nullptr, 0, nullptr, false);
                if (!clothingClass) continue;

                if (!clothingClass->IsRooted())
                    clothingClass->AddToRoot();

                bool found = false;

                if (cat.SlotIndex >= 0 && (unsigned int)cat.SlotIndex < items.Count)
                {
                    if (!cat.OriginalClass && items[cat.SlotIndex])
                        cat.OriginalClass = items[cat.SlotIndex];

                    cat.AppliedClass      = clothingClass;
                    items[cat.SlotIndex]  = clothingClass;
                    found = true;
                }
                else
                {
                    for (unsigned int i = 0; i < items.Count; i++)
                    {
                        if (items[i] && cat.Detector(items[i]))
                        {
                            if (!cat.OriginalClass)
                                cat.OriginalClass = items[i];

                            cat.SlotIndex    = (int)i;
                            cat.AppliedClass = clothingClass;
                            items[i]         = clothingClass;
                            found = true;
                            break;
                        }
                    }
                }

                if (!found && items.Count < items.Max)
                {
                    cat.SlotIndex           = (int)items.Count;
                    cat.AppliedClass        = clothingClass;
                    items[items.Count]      = clothingClass;
                    items.Count++;
                }

                comp->OnRep_Loadout(comp->LoadoutContainer);
            }
            else if (cat.CurrentSkinIndex == 0 && cat.NeedReset)
            {
                cat.NeedReset = false;

                bool found = false;

                if (cat.SlotIndex >= 0 && (unsigned int)cat.SlotIndex < items.Count)
                {
                    if (cat.OriginalClass)
                        items[cat.SlotIndex] = cat.OriginalClass;
                    else
                    {
                        for (unsigned int j = (unsigned int)cat.SlotIndex; j < items.Count - 1; j++)
                            items[j] = items[j + 1];
                        items.Count--;
                    }
                    found = true;
                }
                else if (cat.AppliedClass)
                {
                    for (unsigned int i = 0; i < items.Count; i++)
                    {
                        if (items[i] == cat.AppliedClass)
                        {
                            if (cat.OriginalClass)
                                items[i] = cat.OriginalClass;
                            else
                            {
                                for (unsigned int j = i; j < items.Count - 1; j++)
                                    items[j] = items[j + 1];
                                items.Count--;
                            }
                            found = true;
                            break;
                        }
                    }
                }

                if (found)
                {
                    cat.SlotIndex     = -1;
                    cat.AppliedClass  = nullptr;
                    cat.OriginalClass = nullptr;
                    comp->OnRep_Loadout(comp->LoadoutContainer);
                }
            }
        }
    }
}
