#pragma once

#include "Core.hpp"

namespace mantle::sdk {

 // namespace detail

class ScopedListener {
public:
    ScopedListener() = default;
    ScopedListener(const MantleEventApi* api, uint64_t id, std::shared_ptr<void> ownedCb = nullptr)
        : api_(api), id_(id), ownedCb_(std::move(ownedCb)) {}
    ~ScopedListener() { reset(); }

    ScopedListener(const ScopedListener&) = delete;
    ScopedListener& operator=(const ScopedListener&) = delete;

    ScopedListener(ScopedListener&& other) noexcept
        : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedListener& operator=(ScopedListener&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            ownedCb_ = std::move(other.ownedCb_);
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (api_ && api_->unregister && id_ != 0) {
            api_->unregister(id_);
        }
        api_ = nullptr;
        id_ = 0;
        ownedCb_.reset();
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleEventApi* api_ = nullptr;
    uint64_t id_ = 0;
    std::shared_ptr<void> ownedCb_;
};

class EventManager {
public:

#include "detail/EventManagerPart1.hpp"
#include "detail/EventManagerPart2.hpp"
#include "detail/EventManagerPart3.hpp"
#include "detail/EventManagerPart4.hpp"
#include "detail/EventManagerPart5.hpp"
#include "detail/EventManagerPart6.hpp"

private:
    const MantleEventApi* api_ = nullptr;
};

} // namespace mantle::sdk
