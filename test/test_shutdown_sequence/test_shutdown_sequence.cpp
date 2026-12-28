#include "openosc/application/shutdown_sequence.hpp"
#include <unity.h>

using namespace openosc;

namespace {
class Steps final : public ShutdownSequence::Steps {
public:
    bool prepare() override { return true; }
    bool screenshotBusy() override { return false; }
    void cancelScreenshot() override {}
    bool saveTheme() override { return true; }
    bool savePreferences() override { return true; }
    void stopInstruments() override { stopRequested = true; }
    bool instrumentsStopped() override { return companionAsleep; }
    void cancelRecorders() override { recordersCancelled = true; }
    bool unmount() override { unmounted = true; return true; }
    bool restoreAddressing() override { return true; }
    void notice(const char *) override {}
    void finish(ShutdownAction) override { finished = true; }
    bool resume() override { return true; }

    bool companionAsleep = false;
    bool stopRequested = false, recordersCancelled = false, unmounted = false, finished = false;
};
}

void setUp() {}
void tearDown() {}

void test_power_off_waits_for_companion_sleep() {
    ShutdownSequence sequence;
    Steps steps;
    constexpr uint32_t start = 100;

    TEST_ASSERT_TRUE(sequence.begin(ShutdownAction::PowerOff, start, steps));
    TEST_ASSERT_TRUE(steps.stopRequested);
    sequence.service(start + ShutdownSequence::FinishMs - 1, steps);
    TEST_ASSERT_FALSE(steps.unmounted);
    TEST_ASSERT_FALSE(steps.finished);

    steps.companionAsleep = true;
    sequence.service(start + ShutdownSequence::FinishMs - 1, steps);
    TEST_ASSERT_TRUE(steps.unmounted);
    TEST_ASSERT_TRUE(steps.finished);
}

void test_power_off_continues_after_companion_timeout() {
    ShutdownSequence sequence;
    Steps steps;
    constexpr uint32_t start = 100;

    TEST_ASSERT_TRUE(sequence.begin(ShutdownAction::PowerOff, start, steps));
    sequence.service(start + ShutdownSequence::FinishMs - 1, steps);
    TEST_ASSERT_FALSE(steps.finished);

    sequence.service(start + ShutdownSequence::FinishMs, steps);
    TEST_ASSERT_TRUE(steps.recordersCancelled);
    TEST_ASSERT_TRUE(steps.unmounted);
    TEST_ASSERT_FALSE(steps.finished);

    sequence.service(start + ShutdownSequence::FinishMs + ShutdownSequence::NoticeMs, steps);
    TEST_ASSERT_TRUE(steps.finished);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_power_off_waits_for_companion_sleep);
    RUN_TEST(test_power_off_continues_after_companion_timeout);
    return UNITY_END();
}
