#pragma once
#include "player.hpp"

namespace rbx {

    inline instance GetLocalHumanoid() {
        auto player = GetLocalPlayer();
        if (!player.Valid()) return instance(0);

        auto character = player.FindFirstChild("Character");
        if (!character.Valid())
            character = GetService("Workspace").FindFirstChild(player.GetName());

        return character.FindFirstChild("Humanoid");
    }

    inline void SetWalkspeed(float speed) {
        auto humanoid = GetLocalHumanoid();
        if (!humanoid.Valid()) return;

        memory::Write<float>(humanoid.address + Offsets::Humanoid::Walkspeed, speed);
        memory::Write<float>(humanoid.address + Offsets::Humanoid::WalkspeedCheck, speed);
    }

    inline void SetJumpPower(float power) {
        auto humanoid = GetLocalHumanoid();
        if (!humanoid.Valid()) return;

        memory::Write<float>(humanoid.address + Offsets::Humanoid::JumpPower, power);
    }

}