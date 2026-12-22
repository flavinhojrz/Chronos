#include "systems/TimeHistory.hpp"

#include <algorithm>

namespace chronos {

TimeHistory::TimeHistory(std::size_t capacity)
    : buffer_(capacity > 0 ? capacity : Config::kHistoryCapacity) {}

const WorldState& TimeHistory::atLogical(std::size_t logicalIdx) const {
    return buffer_[(head_ + logicalIdx) % buffer_.size()];
}

WorldState& TimeHistory::atLogicalMut(std::size_t logicalIdx) {
    return buffer_[(head_ + logicalIdx) % buffer_.size()];
}

void TimeHistory::reset(const WorldState& initial) {
    head_ = 0;
    count_ = 1;
    buffer_[0] = initial;
}

void TimeHistory::record(const WorldState& state) {
    if (count_ < buffer_.size()) {
        const std::size_t idx = (head_ + count_) % buffer_.size();
        buffer_[idx] = state;
        count_++;
    } else {
        buffer_[head_] = state;
        head_ = (head_ + 1) % buffer_.size();
    }
}

void TimeHistory::replaceCurrent(const WorldState& state) {
    if (count_ == 0) {
        reset(state);
        return;
    }
    atLogicalMut(count_ - 1) = state;
}

void TimeHistory::truncateAfter(Tick targetTick) {
    while (count_ > 0 && atLogical(count_ - 1).tick > targetTick) {
        count_--;
    }
}

Tick TimeHistory::oldestTick() const {
    if (count_ == 0) {
        return 0;
    }
    return atLogical(0).tick;
}

Tick TimeHistory::newestTick() const {
    if (count_ == 0) {
        return 0;
    }
    return atLogical(count_ - 1).tick;
}

Tick TimeHistory::availableRewindTicks() const {
    if (count_ <= 1) {
        return 0;
    }
    const Tick newest = newestTick();
    const Tick oldest = oldestTick();
    return newest > oldest ? (newest - oldest) : 0;
}

float TimeHistory::availableRewindSeconds() const {
    const Tick ticks = std::min<Tick>(availableRewindTicks(), Config::kMaxRewindTicks);
    return static_cast<float>(ticks) / static_cast<float>(Config::kTicksPerSecond);
}

bool TimeHistory::canRewind() const {
    return availableRewindTicks() >= static_cast<Tick>(Config::kMinRewindTicks);
}

Tick TimeHistory::rewindTargetTick() const {
    if (count_ == 0) {
        return 0;
    }
    const Tick newest = newestTick();
    const Tick oldest = oldestTick();
    const Tick maxBack = static_cast<Tick>(Config::kMaxRewindTicks);
    if (newest > oldest + maxBack) {
        return newest - maxBack;
    }
    return oldest;
}

std::optional<WorldState> TimeHistory::snapshotAt(Tick tick) const {
    for (std::size_t i = 0; i < count_; ++i) {
        const WorldState& ws = atLogical(i);
        if (ws.tick == tick) {
            return ws;
        }
    }
    return std::nullopt;
}

} // namespace chronos
