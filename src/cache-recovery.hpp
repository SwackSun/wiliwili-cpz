// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <optional>

namespace cm0 {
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
