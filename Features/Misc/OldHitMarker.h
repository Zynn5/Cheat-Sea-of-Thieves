#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class OldHitMarker : public Xore::Module
    {
    public:
        OldHitMarker();

        bool CanExecute() override;
        void Tick()       override;

        static void OnCall(void* DispatcherComponent, UScriptStruct*& EventStruct, UScriptStruct*& ExtraStruct, void*& Payload);

    private:
        inline static bool s_Executable = false;
    };
}
