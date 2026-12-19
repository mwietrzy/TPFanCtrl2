#pragma once

// Pure policy shared with the regression test. A zero/sentinel/filtered-out
// temperature cannot authorize Smart mode; require two fresh usable cycles.
inline bool UsableSmartTemperature(int temperature) {
    return temperature > 0 && temperature <= 110;
}

inline bool ResumeSampleReady(int temperature, bool awake, bool delayElapsed, int& validSamples) {
    if (!awake || !delayElapsed || !UsableSmartTemperature(temperature)) {
        validSamples = 0;
        return false;
    }
    if (validSamples < 2)
        ++validSamples;
    return validSamples >= 2;
}
