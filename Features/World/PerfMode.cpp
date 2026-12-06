#include "PerfMode.h"
#include "Includes.h"

namespace Features
{
    PerfMode::PerfMode(): Xore::Module("PerfMode") {}

    bool PerfMode::CanExecute()
    {
        return IsPlaying() && UAthenaGameViewportClient::AthenaGameViewportClient;
    }

    void PerfMode::OnChange() {}

    void PerfMode::Tick()
    {
        bool want = cfg.World.perfMode;
        if (want == s_LastState)
            return;

        s_LastState = want;

        auto* mgr = IConsoleManager::Get();
        if (!mgr) return;

        static FNullOutputDevice NullAr;

        if (want)
        {
            GameUtils::SetViewMode(UAthenaGameViewportClient::AthenaGameViewportClient, 10);
            mgr->ProcessUserConsoleInput(L"r.ShadowQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.HFShadowQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.PostProcessQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.AmbientOcclusionLevels 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.SSR.Quality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.BloomQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.DepthOfFieldQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.MotionBlurQuality 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.Tonemapper.Quality 0", &NullAr, nullptr);
        }
        else
        {
            GameUtils::SetViewMode(UAthenaGameViewportClient::AthenaGameViewportClient, VMI_Lit);
            mgr->ProcessUserConsoleInput(L"r.ShadowQuality 3", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.HFShadowQuality 1", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.PostProcessQuality 3", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.AmbientOcclusionLevels -1", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.SSR.Quality 3", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.BloomQuality 5", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.DepthOfFieldQuality 2", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.MotionBlurQuality 4", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"r.Tonemapper.Quality 1", &NullAr, nullptr);
        }
    }
}
