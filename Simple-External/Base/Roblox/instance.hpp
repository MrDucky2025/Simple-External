#pragma once
#include "../Memory/memory.hpp"
#include "offsets.hpp"
#include <vector>
#include <string>

class instance {
public:
    uintptr_t address;

    instance(uintptr_t addr) : address(addr) {}

    std::string GetName() const {
        auto container = memory::Read<uintptr_t>(address + Offsets::Instance::NameContainer);
        if (!container) return {};
        return memory::ReadString(container);
    }

    std::vector<instance> GetChildren() const {
        auto start = memory::Read<uintptr_t>(address + Offsets::Instance::ChildrenStart);
        if (!start) return {};

        auto end = memory::Read<uintptr_t>(start + Offsets::Instance::ChildrenEnd);

        std::vector<instance> children;
        for (auto ptr = memory::Read<uintptr_t>(start); ptr != end; ptr += 0x10) {
            auto child = memory::Read<uintptr_t>(ptr);
            if (child) children.emplace_back(child);
        }

        return children;
    }

    instance FindFirstChild(std::string_view target) const {
        for (const auto& child : GetChildren()) {
            if (child.GetName() == target)
                return child;
        }
        return instance(0);
    }

    bool Valid() const { 
        return address != 0; 
    }
};