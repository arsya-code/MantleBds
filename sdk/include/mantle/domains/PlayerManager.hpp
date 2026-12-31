#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class PlayerManager {
public:

#include "detail/PlayerManagerPart1.hpp"
#include "detail/PlayerManagerPart2.hpp"
#include "detail/PlayerManagerPart3.hpp"
#include "detail/PlayerManagerPart4.hpp"

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePlayerApi* api_ = nullptr;
};

} // namespace mantle::sdk
