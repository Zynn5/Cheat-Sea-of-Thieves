#pragma once
#include <Windows.h>
#include "World.h"

namespace Game
{
    class ServerMove
    {
    public:
        static void OnProcessEvent(UObject* obj, UFunction* function, void* params);

    private:
        inline static int32_t s_ServerMoveIdx     = -1;
        inline static int32_t s_ServerMoveDualIdx = -1;
    };
}
