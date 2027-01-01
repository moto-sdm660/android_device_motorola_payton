/*
 * SPDX-FileCopyrightText: 2027 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>

#include <vector>

#include "UsbWatch.h"

// Drives UsbWatch like main() does: one sample per report, one per second while busy
class Bus {
  public:
    UsbWatch watch;
    UsbSample now{.online = true, .bound = true, .suspended = false, .state = "configured"};
    std::vector<int64_t> rescues;
    int64_t t = 0;
    int samples = 0;

    void sample(bool notified) {
        now.notified = notified;
        samples++;
        if (watch.step(t, now)) rescues.push_back(t);
    }
    void report(const std::string& state, bool suspended = false) {
        now.state = state;
        now.suspended = suspended;
        sample(true);
    }
    void wait(int64_t ms) {
        for (int64_t end = t + ms; t < end;) {
            t += 1000;
            if (watch.busy()) sample(false);
        }
    }
    // Times and states of a real drop, recorded on payton
    void drop() {
        const int64_t t0 = t;
        const struct { int64_t ms; const char* state; } events[] = {
                {100, "default"},     {187, "not attached"}, {795, "default"},
                {971, "default"},     {1055, "addressed"},   {1572, "default"},
                {2223, "default"},    {2375, "addressed"},   {2401, "configured"},
        };
        for (const auto& e : events) {
            t = t0 + e.ms;
            report(e.state);
        }
        now.suspended = true;  // the host gives up; the state stays "configured"
    }
};

TEST(UsbWatch, IdleWhileHealthy) {
    Bus b;
    b.report("configured");
    b.wait(3600000);
    EXPECT_TRUE(b.rescues.empty());
    EXPECT_LT(b.samples, 70);
}

TEST(UsbWatch, RecoversARecordedDropOnce) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    const int64_t start = b.t;
    b.drop();
    b.wait(12000);
    ASSERT_EQ(b.rescues.size(), 1u);
    EXPECT_GE(b.rescues[0] - start, 2401 + UsbWatch::kQuietMs);
    b.report("not attached");
    b.report("configured");
    b.wait(600000);
    EXPECT_EQ(b.rescues.size(), 1u);
    b.drop();
    b.wait(12000);
    EXPECT_EQ(b.rescues.size(), 2u);
}

TEST(UsbWatch, GivesUp) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.drop();
    b.wait(3600000);
    EXPECT_EQ(b.rescues.size(), 3u);
    EXPECT_FALSE(b.watch.busy());
}

TEST(UsbWatch, GivesUpEvenIfEveryAttemptReports) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.drop();
    for (int i = 0; i < 20; i++) {
        b.wait(60000);
        b.report("default");
        b.now.suspended = true;
    }
    EXPECT_EQ(b.rescues.size(), 3u);
}

TEST(UsbWatch, HostThatRecoversByItself) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.drop();
    b.now.suspended = false;
    b.wait(600000);
    EXPECT_TRUE(b.rescues.empty());
}

TEST(UsbWatch, SleepingHost) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.now.suspended = true;
    b.sample(false);
    b.wait(3600000);
    EXPECT_TRUE(b.rescues.empty());
}

TEST(UsbWatch, WallCharger) {
    Bus b;
    b.report("not attached");
    b.wait(3600000);
    EXPECT_TRUE(b.rescues.empty());
    EXPECT_FALSE(b.watch.busy());
}

TEST(UsbWatch, Unplugged) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.now.online = false;
    b.report("not attached");
    b.wait(3600000);
    EXPECT_TRUE(b.rescues.empty());
    EXPECT_FALSE(b.watch.busy());
}

TEST(UsbWatch, FunctionsTurnedOff) {
    Bus b;
    b.report("configured");
    b.wait(120000);
    b.now.bound = false;
    b.report("not attached");
    b.wait(3600000);
    EXPECT_TRUE(b.rescues.empty());
}
