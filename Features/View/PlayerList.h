#pragma once

#include "Module.hpp"

namespace Features
{
    class PlayerList : public Xore::Module
    {
    public:
        PlayerList();

        bool CanExecute() override;
        void Tick()       override;
    };
}