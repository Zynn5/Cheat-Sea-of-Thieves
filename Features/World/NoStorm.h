#pragma once

#include "Module.hpp"

namespace Features
{
    class NoStorm : public Xore::Module
    {
    public:
        NoStorm();

        void OnExecute(float deltaTime) override;
        bool CanExecute() override;
        void Tick() override;

        static void OnChange();

    private:
        inline static bool s_NeedActive;
    };
}