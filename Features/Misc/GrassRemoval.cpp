#include "GrassRemoval.h"
#include "Includes.h"

namespace Features
{
    GrassRemoval::GrassRemoval(): Xore::Module("GrassRemoval") {}

    bool GrassRemoval::CanExecute()
    {
        return IsPlaying() && Cache::Controller;
    }

    void GrassRemoval::Tick()
    {
        bool want = cfg.World.grassRemoval;
        if (want == s_LastState)
            return;

        s_LastState = want;

        auto* mgr = IConsoleManager::Get();
        if (!mgr) return;

        static FNullOutputDevice NullAr;

        if (want)
        {
            mgr->ProcessUserConsoleInput(L"grass.DensityScale 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"foliage.DensityScale 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"foliage.DiscardDataOnLoad 1", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"grass.DiscardDataOnLoad 1", &NullAr, nullptr);
        }
        else
        {
            mgr->ProcessUserConsoleInput(L"grass.DensityScale 1", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"foliage.DensityScale 1", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"foliage.DiscardDataOnLoad 0", &NullAr, nullptr);
            mgr->ProcessUserConsoleInput(L"grass.DiscardDataOnLoad 0", &NullAr, nullptr);
        }
    }
}
