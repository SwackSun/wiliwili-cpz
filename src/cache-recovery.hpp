// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <chrono>
#include <optional>

namespace cm0 {
// The hardware pipeline can also stop both clocks after buffering. In that
// case audio time cannot measure the stall, so use elapsed time instead.
class FullHdStall {
    using Clock = std::chrono::steady_clock;
    Clock::time_point since{};
    std::optional<double> lastAudio;
    double lastPosition = 0;

public:
    bool stalled(Clock::time_point now, double audio, double position, double buffered) {
        if (buffered < 3.0) {
            lastAudio.reset();
            return false;
        }
        if (!lastAudio || audio != *lastAudio || position != lastPosition) {
            since = now;
            lastAudio = audio;
            lastPosition = position;
        }
        return now - since >= std::chrono::seconds(5);
    }
};

// Observe only the interval following a real cache pause. Audio media time
// excludes time spent waiting for the network or paused by the user.
class CacheRecovery {
public:
    void cachePaused(bool paused) {
        if (paused) {
            *this = {};
            buffering = true;
        } else if (buffering) {
            buffering = false;
            watching = true;
        }
    }
    bool active() const { return watching; }
    void newFrame() { fresh = true; }

    bool stalled(double audio) {
        if (!watching) return false;
        if (!start || audio < *start || audio < lastFrame) {
            start = audio;
            lastFrame = audio;
        }
        if (fresh) {
            lastFrame = audio;
            fresh = false;
            if (audio - *start >= 3.0) watching = false;
        }
        if (audio - lastFrame < 3.0) return false;
        watching = false;
        return true;
    }

private:
    bool buffering = false, watching = false, fresh = false;
    std::optional<double> start;
    double lastFrame = 0;
};
}
