#pragma once
#include <d3d11.h>
#include <dwmapi.h>
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace render {
    inline HWND hwnd = nullptr;
    inline WNDCLASSEXW wc = {};
    inline ID3D11Device* device = nullptr;
    inline ID3D11DeviceContext* ctx = nullptr;
    inline IDXGISwapChain* swapchain = nullptr;
    inline ID3D11RenderTargetView* rtv = nullptr;

    inline void CreateRenderTarget() {
        ID3D11Texture2D* buffer = nullptr;
        swapchain->GetBuffer(0, IID_PPV_ARGS(&buffer));
        device->CreateRenderTargetView(buffer, nullptr, &rtv);
        buffer->Release();
    }

    inline void CleanupRenderTarget() {
        if (rtv) { rtv->Release(); rtv = nullptr; }
    }

    inline bool CreateDevice(HWND wnd) {
        DXGI_SWAP_CHAIN_DESC sd = {};
        sd.BufferCount = 2;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = wnd;
        sd.SampleDesc.Count = 1;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        D3D_FEATURE_LEVEL level;
        if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
            nullptr, 0, D3D11_SDK_VERSION, &sd, &swapchain, &device, &level, &ctx)))
            return false;

        CreateRenderTarget();
        return true;
    }

    inline void Cleanup() {
        CleanupRenderTarget();
        if (swapchain) { swapchain->Release(); swapchain = nullptr; }
        if (ctx) { ctx->Release(); ctx = nullptr; }
        if (device) { device->Release(); device = nullptr; }
    }

    inline LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
            return true;

        if (msg == WM_SIZE && swapchain && wParam != SIZE_MINIMIZED) {
            CleanupRenderTarget();
            swapchain->ResizeBuffers(0, LOWORD(lParam), HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }

        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    inline bool Init() {
        wc = { sizeof(wc), CS_CLASSDC, WndProc, 0, 0, GetModuleHandle(nullptr),
               nullptr, nullptr, nullptr, nullptr, L"overlay", nullptr };
        RegisterClassExW(&wc);

        hwnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_LAYERED,
            wc.lpszClassName, L"overlay", WS_POPUP,
            0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
            nullptr, nullptr, wc.hInstance, nullptr
        );

        SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);

        if (!CreateDevice(hwnd)) {
            Cleanup();
            DestroyWindow(hwnd);
            UnregisterClassW(wc.lpszClassName, wc.hInstance);
            return false;
        }

        ShowWindow(hwnd, SW_SHOW);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;

        ImFontConfig fontConfig;
        fontConfig.OversampleH = 2;
        fontConfig.OversampleV = 2;
        io.Fonts->AddFontDefault(&fontConfig);

        ImGuiStyle& style = ImGui::GetStyle();
        style.AntiAliasedLines = true;
        style.AntiAliasedLinesUseTex = true;
        style.AntiAliasedFill = true;

        ImGui_ImplWin32_Init(hwnd);
        ImGui_ImplDX11_Init(device, ctx);

        return true;
    }

    inline void BeginFrame() {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

    inline void EndFrame() {
        ImGui::Render();

        constexpr float clear[4] = { 0.f, 0.f, 0.f, 0.f };
        ctx->OMSetRenderTargets(1, &rtv, nullptr);
        ctx->ClearRenderTargetView(rtv, clear);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        swapchain->Present(1, 0);
    }

    inline void Shutdown() {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        Cleanup();
        DestroyWindow(hwnd);
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
    }
}

// if you have errors use vcpkg to install imgui and that should fix it
// if you don't know how to use vcpkg then just download imgui and add it to your project and include the files in your project