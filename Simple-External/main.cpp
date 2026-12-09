#include <iostream>
#include "ImGui/ui.hpp"
#include <Roblox/Log.hpp>

int main() {
    if (!memory::Attach(L"RobloxPlayerBeta.exe")) {
        logger::info("roblox rejected us :(\n");
        return 1;
    }

    if (!render::Init()) {
        logger::info("render is fucked yay\n");
        return 1;
    }

    logger::info("it worked yay");

    //logger::check("datamodel", rbx::GetDataModel().Valid());
    //logger::check("players", rbx::GetService("Players").Valid());
    //logger::check("workspace", rbx::GetService("Workspace").Valid());
    //logger::check("localplayer", rbx::GetLocalPlayer().Valid());
    //logger::check("humanoid", rbx::GetLocalHumanoid().Valid());

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (WaitForSingleObject(memory::handle, 0) == WAIT_OBJECT_0) {
            MessageBoxA(0, "Roblox closed :(", "rip", MB_OK);
            break;
        }

        if (GetAsyncKeyState(VK_INSERT) & 1)
            ui::open = !ui::open;

        render::BeginFrame();
        ui::Draw();
        render::EndFrame();
    }

    render::Shutdown();
    return 0;
}