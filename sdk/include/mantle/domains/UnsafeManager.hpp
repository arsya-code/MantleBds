#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class UnsafeManager {
public:
    explicit UnsafeManager(const MantleUnsafeApi* api = nullptr) : api_(api) {}

    void* scanSignature(const std::string& aobPattern) const {
        return (api_ && api_->scanSignature) ? api_->scanSignature(aobPattern.c_str()) : nullptr;
    }
    bool installHook(void* target, void* detour, void** originalOut) const {
        return api_ && api_->installHook && api_->installHook(target, detour, originalOut);
    }

    const MantleUnsafeApi* raw() const { return api_; }
    const MantleUnsafeApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleUnsafeApi* api_ = nullptr;
};

} // namespace mantle::sdk
