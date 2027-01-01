/*
 * SPDX-FileCopyrightText: 2027 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * The USB link can die when the cellular radio comes up: the host resets the
 * phone a few times, gives up, and the controller still says "configured".
 * Reconnect the gadget when that happens.
 */

#define LOG_TAG "usb_rescue"

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/strings.h>
#include <android-base/unique_fd.h>
#include <fcntl.h>
#include <poll.h>
#include <time.h>
#include <unistd.h>

#include "UsbWatch.h"

using android::base::ReadFileToString;
using android::base::Trim;
using android::base::unique_fd;
using android::base::WriteStringToFd;

static const std::string kGadgetUdc = "/config/usb_gadget/g1/UDC";
static const std::string kOnline = "/sys/class/power_supply/pm660-charger/online";

static std::string read(const std::string& path) {
    std::string value;
    ReadFileToString(path, &value, true);
    return Trim(value);
}

static int64_t nowMs() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000LL + ts.tv_nsec / 1000000;
}

static bool writeGadgetUdc(const std::string& value) {
    unique_fd fd(open(kGadgetUdc.c_str(), O_WRONLY | O_CLOEXEC));
    return fd >= 0 && WriteStringToFd(value, fd);
}

static bool waitForGadget(const std::string& udc) {
    for (int i = 0; i < 20; i++) {
        if (read(kGadgetUdc) == udc) return true;
        usleep(100000);
    }
    return false;
}

static bool reconnect(const std::string& controller) {
    if (!writeGadgetUdc("none")) {
        PLOG(ERROR) << "Failed to unbind the gadget";
        return false;
    }
    // Long enough for the host to notice
    usleep(500000);
    // The gadget HAL binds it again by itself when adb or MTP are enabled
    if (waitForGadget(controller)) return true;
    if (!writeGadgetUdc(controller) && !waitForGadget(controller)) {
        LOG(ERROR) << "Failed to bind the gadget";
        return false;
    }
    return true;
}

int main(int argc, char** argv) {
    android::base::InitLogging(argv, android::base::LogdLogger(android::base::SYSTEM));

    const std::string controller =
            android::base::GetProperty("ro.boot.usbcontroller", "a800000.dwc3");
    const std::string udc = "/sys/class/udc/" + controller;

    if (argc > 1 && std::string(argv[1]) == "--reconnect") {
        return reconnect(controller) ? 0 : 1;
    }

    unique_fd fd;
    UsbWatch watch;
    bool notified = false;
    while (true) {
        // The controller goes away while the phone is the USB host
        if (fd < 0) {
            fd.reset(open((udc + "/state").c_str(), O_RDONLY | O_CLOEXEC));
            if (fd < 0) {
                sleep(10);
                continue;
            }
            watch = UsbWatch();
            notified = false;
        }

        // Reading it is what arms the next notification
        char buf[32] = {};
        if (pread(fd, buf, sizeof(buf) - 1, 0) < 0) {
            fd.reset();
            sleep(1);
            continue;
        }

        UsbSample s;
        s.notified = notified;
        s.state = Trim(buf);
        s.online = read(kOnline) == "1";
        s.bound = read(kGadgetUdc) == controller;
        s.suspended = read(udc + "/device/gadget.0/suspended") == "1";

        if (watch.step(nowMs(), s)) {
            LOG(WARNING) << "The USB link died (" << s.state << "), reconnecting, attempt "
                         << watch.attempts();
            reconnect(controller);
        }

        pollfd pfd = {.fd = fd, .events = POLLPRI};
        notified = poll(&pfd, 1, watch.busy() ? 1000 : -1) > 0;
    }
}
