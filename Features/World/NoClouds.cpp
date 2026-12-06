#include "NoClouds.h"
#include "Includes.h"

namespace Features
{
    NoClouds::NoClouds(): Xore::Module("NoClouds") {}

    bool NoClouds::CanExecute()
    {
        return IsPlaying() && CloudsExist();
    }

    void NoClouds::OnChange() {}

    void NoClouds::Tick()
    {
        for (auto* cloud : Cache::Clouds)
        {
            if (!cloud) continue;
            cloud->SetActorHiddenInGame(cfg.World.noClouds);
        }
    }
}