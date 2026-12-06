#pragma once
#include <Windows.h>
#include "World.h"

namespace Game
{
    class ActionStateMachine
    {
    public:

        static void OnSendActionState(UObject* obj, UFunction* function, void* params);
        static void OnSendRequestAction(UObject* obj, UFunction* function, void* params);
     
    private:

        inline static int32_t FunctionIndex = -1;
        inline static int32_t FunctionIndex2 = -1;
    };
}