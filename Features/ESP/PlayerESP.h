#pragma once

#include "World.h"
#include "Cached.h"
#include "Module.hpp"
#include "Hook/DrawIndexed.h"

namespace Features
{
    class PlayerESP : public Xore::Module
    {
    public:
        PlayerESP();

        void Sleep()      override;
        bool CanExecute() override;
        void Tick()       override;

        static void OnCall(ID3D11DeviceContext* pContext, UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation);

    private:
        inline static UMaterial* chamMaterial = nullptr;

        inline static bool HasCham(AAthenaPlayerCharacter* player)
        {
            return std::find(Cache::chamCharacters.begin(), Cache::chamCharacters.end(), player) != Cache::chamCharacters.end();
        }

        inline static void CleanupChams()
        {
            for (auto player : Cache::chamCharacters)
            {
                if (player)
                {
                    auto Mesh = (USkinnedMeshComponent*)player->GetThirdPersonMeshComponent();
                    if (Mesh)
                    {
                        Mesh->ResetDefaultMaterials();
                    }
                }
            }
            Cache::chamCharacters.clear();
        }
    };
}