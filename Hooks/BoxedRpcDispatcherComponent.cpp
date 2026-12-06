#include "BoxedRpcDispatcherComponent.h"
#include "Theard/Features/Features.h"


namespace Game
{
    void BoxedRpcDispatcherComponent::OnSendRpc(UObject* obj, UFunction* function, void* params)
    {
        if (!function)
            return;

        if (FunctionIndex == -1)
        {
            if (function->GetFullName().compare("Function AthenaEngine.BoxedRpcDispatcherComponent.Server_SendRpc") == 0)
            {
                FunctionIndex = function->GetInternalIndex();
            }
        }

        if (function->GetInternalIndex() == FunctionIndex)
        {
            auto* rpc = reinterpret_cast<FSerialisedRpc*>(params);
            Features::OnSerialisedRpc(rpc);
        }
    }

    void BoxedRpcDispatcherComponent::OnSendClientRpc(UObject* obj, UFunction* function, void* params)
    {
        if (!function)
            return;

        if (FunctionIndex1 == -1)
        {
            if (function->GetFullName().compare("Function AthenaEngine.BoxedRpcDispatcherComponent.Client_SendRpc") == 0)
            {
                FunctionIndex1 = function->GetInternalIndex();
            }
        }

        if (function->GetInternalIndex() == FunctionIndex1)
        {
            auto* rpc = reinterpret_cast<FSerialisedRpc*>(params);
            Features::OnClientRpc(rpc);
        }
    }

}