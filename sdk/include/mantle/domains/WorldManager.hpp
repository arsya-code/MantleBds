#pragma once

#include "Core.hpp"

namespace mantle::sdk {

 // namespace detail

// RAII Guard untuk thread-safe MantleChunkSnapshot
class ScopedChunkSnapshot {
public:
    ScopedChunkSnapshot() = default;
    ScopedChunkSnapshot(const MantleWorldApi* api, const MantleChunkSnapshot* snapshot)
        : api_(api), snapshot_(snapshot) {}
    ~ScopedChunkSnapshot() { reset(); }

    ScopedChunkSnapshot(const ScopedChunkSnapshot&) = delete;
    ScopedChunkSnapshot& operator=(const ScopedChunkSnapshot&) = delete;

    ScopedChunkSnapshot(ScopedChunkSnapshot&& other) noexcept
        : api_(other.api_), snapshot_(other.snapshot_) {
        other.api_ = nullptr;
        other.snapshot_ = nullptr;
    }

    ScopedChunkSnapshot& operator=(ScopedChunkSnapshot&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            snapshot_ = other.snapshot_;
            other.api_ = nullptr;
            other.snapshot_ = nullptr;
        }
        return *this;
    }

    void reset() {
        if (snapshot_ &&
            detail::hasFn(api_, offsetof(MantleWorldApi, freeChunkSnapshot), &MantleWorldApi::freeChunkSnapshot)) {
            api_->freeChunkSnapshot(snapshot_);
        }
        api_ = nullptr;
        snapshot_ = nullptr;
    }

    const MantleChunkSnapshot* get() const { return snapshot_; }
    const MantleChunkSnapshot* operator->() const { return snapshot_; }
    explicit operator bool() const { return snapshot_ != nullptr; }

private:
    const MantleWorldApi* api_ = nullptr;
    const MantleChunkSnapshot* snapshot_ = nullptr;
};

// 10 Modular Domain Wrappers (World, Entity, Ui, Scoreboard, Messenger,
// Diagnostics, Packet, Recipe, Http, Database)

class WorldManager {
public:

#include "detail/WorldManagerPart1.hpp"
#include "detail/WorldManagerPart2.hpp"
#include "detail/WorldManagerPart3.hpp"

private:
    const MantleWorldApi* api_ = nullptr;
};

} // namespace mantle::sdk
