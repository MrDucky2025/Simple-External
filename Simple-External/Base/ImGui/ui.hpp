#pragma once
#include <imgui.h>
#include "helper.hpp"
#include "render.hpp"
#include "../Roblox/Features/humanoid.hpp"
#include "../Roblox/Features/workspace.hpp"

namespace ui {
    inline void Draw() {
        if (!open)
            return;

        ImGui::SetNextWindowSize({ 300.f, 220.f }, ImGuiCond_FirstUseEver);
        ImGui::Begin("menu", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

        ImGui::Checkbox("Enable", &enabled);

        if (enabled) {
            if (ImGui::SliderFloat("Walkspeed", &walkspeed, 0.f, 500.f))
                rbx::SetWalkspeed(walkspeed);

            if (ImGui::SliderFloat("Jump Power", &jumppower, 0.f, 500.f))
                rbx::SetJumpPower(jumppower);

            if (ImGui::SliderFloat("Gravity", &gravity, 0.f, 500.f))
                rbx::SetGravity(gravity);

            if (ImGui::Button("Reset")) {
                walkspeed = 16.f;
                jumppower = 50.f;
                gravity = 196.2f;

                rbx::SetWalkspeed(walkspeed);
                rbx::SetJumpPower(jumppower);
                rbx::SetGravity(gravity);
            }
        }

        ImGui::End();
    }
}