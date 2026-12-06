#pragma once
#include "World.h"
#include "Module.hpp"

namespace Features
{
    class AnchorDropper : public Xore::Module
    {
    public:
        AnchorDropper();
        bool CanExecute() override;
        void Tick()       override;

        static constexpr float    kRadiusUU   = 400.f;
        static constexpr uint64_t kCooldownMs = 2000;
        inline static uint64_t    s_LastDropTime = 0;
    };
}
