#pragma once

#include "World.h"
#include "Module.hpp"

namespace Features
{
    class AutoAmmo : public Xore::Module
    {
    public:
        AutoAmmo();

        bool CanExecute() override;
        void Tick()       override;

    private:
        inline static ULONGLONG LastInteractionCheck = 0;
    };
}