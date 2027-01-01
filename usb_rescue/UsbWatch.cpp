/*
 * SPDX-FileCopyrightText: 2027 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "UsbWatch.h"

bool UsbWatch::step(int64_t now, const UsbSample& s) {
    if (!s.online) {
        *this = UsbWatch();
        mState = s.state;
        return false;
    }

    if (s.notified || s.state != mState) {
        mState = s.state;
        mChangedAt = now;
        mHealthySince = -1;
        if (mHadHost) mBroken = true;
    }

    if (s.bound && !s.suspended && s.state == "configured") {
        if (mHealthySince < 0) mHealthySince = now;
        if (now - mHealthySince >= kHealthyMs) {
            mHadHost = true;
            mBroken = false;
        }
        if (now - mHealthySince >= kForgetMs) mAttempts = 0;
        mBusy = !mHadHost || mBroken || mAttempts > 0;
        return false;
    }
    mHealthySince = -1;

    // Nobody to talk to, or nothing left to try: wait for the next report
    mBusy = mBroken ? mAttempts < kMaxAttempts : now - mChangedAt < kQuietMs;
    if (!mBroken || !s.bound || mAttempts >= kMaxAttempts) return false;
    if (now - mChangedAt < kQuietMs || now < mNextTry) return false;

    mAttempts++;
    mNextTry = now + kBackoffMs * mAttempts;
    return true;
}
