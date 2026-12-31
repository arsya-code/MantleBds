#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class EntityManager {
public:

#include "detail/EntityManagerPart1.hpp"
#include "detail/EntityManagerPart2.hpp"
#include "detail/EntityManagerPart3.hpp"

private:
    const MantleEntityApi* api_ = nullptr;
};

} // namespace mantle::sdk
