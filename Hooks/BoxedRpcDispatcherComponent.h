#pragma once
#include <Windows.h>
#include "World.h"

namespace Game
{
    class BoxedRpcDispatcherComponent
    {
    public:

        static void OnSendRpc(UObject* obj, UFunction* function, void* params);
        static void OnSendClientRpc(UObject* obj, UFunction* function, void* params);


    private:

        inline static int32_t FunctionIndex = -1;
        inline static int32_t FunctionIndex1 = -1;
    };
}