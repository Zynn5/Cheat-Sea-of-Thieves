#include "WireframeWater.h"
#include "Includes.h"

namespace Features
{
    WireframeWater::WireframeWater(): Xore::Module("Wireframe Water") {}

    bool WireframeWater::CanExecute()
    {
        return IsPlaying() && WaterReady();
    }

    void WireframeWater::OnChange()
    {
        s_NeedActiveWater = true;
    }

    void WireframeWater::Tick()
    {
        if (Cache::FFTWater != Cache::OldFFTWater)
        {
            s_NeedActiveWater   = true;
            Cache::OldFFTWater = Cache::FFTWater;
        }

        if (s_NeedActiveWater)
        {
            Cache::FFTWater->SetWireframe(cfg.World.wireframeWater);
            s_NeedActiveWater = false;
        }
    }
}