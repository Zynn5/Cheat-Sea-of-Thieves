#include "ActionStateMachine.h"
#include "Theard/Features/Features.h"


namespace Game
{
    void ActionStateMachine::OnSendActionState(UObject* obj, UFunction* function, void* params)
    {
        if (!function)
            return;

        if (FunctionIndex == -1)
        {
            if (function->GetFullName().compare("Function ActionStateMachine.ActionStateMachineComponent.Multicast_PushAction") == 0)
            {
                FunctionIndex = function->GetInternalIndex();
            }
        }

        if (function->GetInternalIndex() == FunctionIndex)
        {
            auto* pushParams = reinterpret_cast<PushActionParams*>(params);
            if (!pushParams || !pushParams->InSerialisedActionStateConstructionInfo)
                return;

            auto* info = reinterpret_cast<FActionStateConstructionInfo*>(pushParams->InSerialisedActionStateConstructionInfo);
            if (!info)
                return;

            Features::OnActionStateMachine(info);
        }
    }

    void ActionStateMachine::OnSendRequestAction(UObject* obj, UFunction* function, void* params)
    {
        if (!function)
            return;

        if (FunctionIndex2 == -1)
        {
            if (function->GetFullName().compare("Function ActionStateMachine.ActionStateMachineComponent.Server_RequestAction") == 0)
            {
                FunctionIndex2 = function->GetInternalIndex();
            }
        }

        if (function->GetInternalIndex() != FunctionIndex2)
            return;

        auto* requestParams = reinterpret_cast<PushActionParams*>(params);

        if (!requestParams || !requestParams->InSerialisedActionStateConstructionInfo)
            return;

        auto* info = reinterpret_cast<FActionStateConstructionInfo*>(requestParams->InSerialisedActionStateConstructionInfo);

        if (!info)
            return;

        Features::OnServerRequestAction(info);
    }
}