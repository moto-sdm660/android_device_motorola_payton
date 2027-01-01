/*
 * SPDX-FileCopyrightText: 2027 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <cstdint>
#include <string>

// What sysfs and configfs say about the USB, at one point in time
struct UsbSample {
    bool online = false;     // the charger sees a cable
    bool bound = false;      // the gadget is bound to the controller
    bool suspended = false;  // the host left the bus idle
    bool notified = false;   // the controller reported a state since the last sample
    std::string state;       // state of the controller: "configured", "default", ...
};

/*
 * Tells a dead link from the silent buses that are normal: a wall charger, a
 * host that sleeps, a gadget with no functions. Only a link that had worked,
 * that the host then reset and that did not come back needs a reconnection.
 */
class UsbWatch {
  public:
    static constexpr int64_t kHealthyMs = 3000;   // configured for this long: it works
    static constexpr int64_t kQuietMs = 8000;     // let the host finish its own retries
    static constexpr int64_t kBackoffMs = 15000;  // grows with every attempt
    static constexpr int64_t kForgetMs = 60000;   // healthy for this long: start over
    static constexpr int kMaxAttempts = 3;

    // Returns true when the gadget has to be reconnected now
    bool step(int64_t now, const UsbSample& s);

    // False when only a new report of the controller can change anything
    bool busy() const { return mBusy; }

    int attempts() const { return mAttempts; }

  private:
    std::string mState;
    int64_t mChangedAt = 0;
    int64_t mHealthySince = -1;
    int64_t mNextTry = 0;
    int mAttempts = 0;
    bool mHadHost = false;
    bool mBroken = false;
    bool mBusy = false;
};
