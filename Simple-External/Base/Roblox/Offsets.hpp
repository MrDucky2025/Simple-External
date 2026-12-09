#pragma once
#include <Windows.h>

namespace Offsets {

    namespace Instance {
		inline uintptr_t NameContainer = 0x68; // Instance -> NameContainer
		inline uintptr_t Parent = 0x60; // Instance -> Parent
		inline uintptr_t ChildrenStart = 0x70; // Instance -> ChildrenStart
		inline uintptr_t ChildrenEnd = 0x8; // Instance -> ChildrenEnd
    }

    namespace Player {
		inline uintptr_t LocalPlayer = 0x118; // Player -> LocalPlayer
    }

    namespace Humanoid {
		inline uintptr_t Walkspeed = 0x1c8; // Humanoid -> Walkspeed
		inline uintptr_t WalkspeedCheck = 0x39c; // Humanoid -> WalkspeedCheck
		inline uintptr_t JumpPower = 0x19c; // Humanoid -> JumpPower
    }

    namespace Workspace {
		inline constexpr uintptr_t World = 0x410; // Workspace -> World
    }

    namespace World {
		inline constexpr uintptr_t Gravity = 0x298; // World -> Gravity
    }

    namespace FakeDataModel {
		inline constexpr uintptr_t Pointer = 0x9B1EF88; // FakeDataModel -> Pointer
		inline constexpr uintptr_t RealDataModel = 0x1F8; // FakeDataModel -> RealDataModel
    }
}

// Thanks to imtheo for the Offsets
// https://offsets.imtheo.lol/Offsets.hpp