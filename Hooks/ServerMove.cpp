#include "ServerMove.h"
#include "Theard/Features/Features.h"

namespace Game
{
    void ServerMove::OnProcessEvent(UObject* obj, UFunction* function, void* params)
    {
        if (!function || !params)
            return;

        if (s_ServerMoveIdx == -1)
        {
            if (function->GetFullName().compare("Function Engine.CharacterMovementComponent.ServerMove") == 0)
                s_ServerMoveIdx = function->GetInternalIndex();
        }

        if (s_ServerMoveDualIdx == -1)
        {
            if (function->GetFullName().compare("Function Engine.CharacterMovementComponent.ServerMoveDual") == 0)
                s_ServerMoveDualIdx = function->GetInternalIndex();
        }

        const int32_t idx = function->GetInternalIndex();

        if (idx == s_ServerMoveIdx)
        {
            auto* p = reinterpret_cast<FServerMoveParams*>(params);
            Features::OnServerMove(p->ClientMovementMode, p->ClientLoc);
        }
        else if (idx == s_ServerMoveDualIdx)
        {
            auto* p = reinterpret_cast<FServerMoveDualParams*>(params);
            Features::OnServerMove(p->ClientMovementMode, p->ClientLoc);
        }
    }
}
