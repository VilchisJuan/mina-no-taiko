#pragma once

#include <cstdint>

namespace mnt {

class Timer {
public:
    Timer();

    void reset();
    int64_t elapsed_us() const;

private:
    uint64_t start_ticks_;
    static uint64_t frequency_;
};

} // namespace mnt
