#include "../fancontrol/resume_validation.h"
#include <cassert>
#include <cstdio>

int main() {
    int count = 0;
    assert(!ResumeSampleReady(48, false, true, count) && count == 0);
    assert(!ResumeSampleReady(48, true, false, count) && count == 0);
    for (int i=0; i<10; ++i)
        assert(!ResumeSampleReady(0, true, true, count) && count == 0);
    assert(!ResumeSampleReady(128, true, true, count) && count == 0);
    assert(!ResumeSampleReady(111, true, true, count) && count == 0);
    assert(!ResumeSampleReady(48, true, true, count) && count == 1);
    assert(!ResumeSampleReady(0, true, true, count) && count == 0);
    assert(!ResumeSampleReady(49, true, true, count) && count == 1);
    assert(ResumeSampleReady(50, true, true, count) && count == 2);
    assert(ResumeSampleReady(51, true, true, count) && count == 2);
    assert(!ResumeSampleReady(48, false, true, count) && count == 0);
    assert(!ResumeSampleReady(49, true, true, count) && count == 1);
    assert(ResumeSampleReady(50, true, true, count));
    assert(!UsableSmartTemperature(-1));
    assert(UsableSmartTemperature(1));
    assert(UsableSmartTemperature(110));
    assert(!UsableSmartTemperature(111));
    std::puts("resume_validation_test: PASS");
}
