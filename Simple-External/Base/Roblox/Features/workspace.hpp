#pragma once
#include "core.hpp"

namespace rbx {

    inline bool SetGravity(float g) {
        auto workspace = GetService("Workspace");
        if (!workspace.Valid()) return false;

        auto world = memory::Read<uintptr_t>(workspace.address + Offsets::Workspace::World);
        if (!world) return false;

        memory::Write<float>(world + Offsets::World::Gravity, g);
        return memory::Read<float>(world + Offsets::World::Gravity) == g;
    }

}