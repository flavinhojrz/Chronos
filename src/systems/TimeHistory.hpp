#pragma once

#include "core/Config.hpp"
#include "core/WorldState.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace chronos {

class TimeHistory {
public:
    explicit TimeHistory(std::size_t capacity = Config::kHistoryCapacity);

    void reset(const WorldState& initial);
    void record(const WorldState& state);
    void replaceCurrent(const WorldState& state);
    void truncateAfter(Tick targetTick);

    bool empty() const { return count_ == 0; }
    std::size_t size() const { return count_; }
    std::size_t capacity() const { return buffer_.size(); }

    Tick oldestTick() const;
    Tick newestTick() const;
    Tick availableRewindTicks() const;
    float availableRewindSeconds() const;

    bool canRewind() const;
    Tick rewindTargetTick() const;
    std::optional<WorldState> snapshotAt(Tick tick) const;

private:
    std::vector<WorldState> buffer_;
    std::size_t head_ = 0;  // índice do mais antigo
    std::size_t count_ = 0;

    const WorldState& atLogical(std::size_t logicalIdx) const;
    WorldState& atLogicalMut(std::size_t logicalIdx);
};

} // namespace chronos
