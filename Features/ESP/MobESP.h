#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class MobESP : public Xore::Module
    {
    public:
        MobESP();

        bool CanExecute() override;
        void Tick()       override;

    private:
        static const char* GetMobName(AAthenaAICharacter* mob);
    };
}
