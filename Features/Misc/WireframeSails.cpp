#include "WireframeSails.h"
#include "Includes.h"

namespace Features
{
    WireframeSails::WireframeSails(): Xore::Module("WireframeSails") {}

    bool WireframeSails::CanExecute()
    {
        return IsPlaying() && SailsExist();
    }

    void WireframeSails::Tick()
    {
        for (auto sail : Cache::Sails)
        {
            if (!sail || !sail->IsA(ASail::StaticClass())) continue;

            for (int j = 0; j < sail->DynamicMaterials.Count; j++)
            {
                auto materialInterface = sail->DynamicMaterials[j];
                if (!materialInterface) continue;

                auto mat = materialInterface->GetBaseMaterial();
                if (!mat) continue;

                mat->Wireframe = cfg.Misc.wireframeMast ? 1 : 0;
            }
        }
    }
}