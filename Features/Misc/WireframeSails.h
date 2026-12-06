#pragma once

#include "Module.hpp"

namespace Features
{
    class WireframeSails : public Xore::Module
    {
    public:
        WireframeSails();

        bool CanExecute() override;
        void Tick()       override;
    };
}