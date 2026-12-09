#pragma once
#include "core.hpp"

namespace rbx {

    inline instance GetLocalPlayer() {
        auto players = GetService("Players");
        if (!players.Valid()) return instance(0);
        return instance(memory::Read<uintptr_t>(players.address + Offsets::Player::LocalPlayer));
    }

}