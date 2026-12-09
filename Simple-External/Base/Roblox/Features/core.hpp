#pragma once
#include "../instance.hpp"

namespace rbx {

    inline instance GetDataModel() {
        auto base = memory::GetModuleBase(L"RobloxPlayerBeta.exe");
        auto fake = memory::Read<uintptr_t>(base + Offsets::FakeDataModel::Pointer);
        auto dm = memory::Read<uintptr_t>(fake + Offsets::FakeDataModel::RealDataModel);
        return instance(dm);
    }

    inline instance GetService(const std::string& name) {
        return GetDataModel().FindFirstChild(name);
    }

}