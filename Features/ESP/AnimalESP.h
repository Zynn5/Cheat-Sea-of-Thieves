#pragma once

#include "Module.hpp"
#include "World.h"

namespace Features
{
    class AnimalESP : public Xore::Module
    {
    public:
        AnimalESP();

        bool CanExecute() override;
        void Tick()       override;

    private:
        static const char* GetFaunaName(AFauna* fauna);
    };
}
