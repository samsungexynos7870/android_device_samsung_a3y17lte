/*
 * Copyright (C) 2024-2026 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "LegacyHAL.h"

#include <android-base/logging.h>

namespace aidl {
namespace android {
namespace hardware {
namespace biometrics {
namespace fingerprint {

bool openHal(fingerprint_notify_t notify) {
    int err;

    if ((err = ss_fingerprint_open(nullptr)) != 0) {
        LOG(ERROR) << "Can't open fingerprint, error: " << err;
        return false;
    }

    if ((err = ss_set_notify_callback(notify)) != 0) {
        LOG(ERROR) << "Can't register fingerprint module callback, error: " << err;
        ss_fingerprint_close();
        return false;
    }

    return true;
}

int request(int cmd, int param) {
    int result = ss_fingerprint_request(cmd, nullptr, 0, nullptr, 0, param);
    LOG(INFO) << "request(cmd=" << cmd << ", param=" << param << ", result=" << result << ")";
    return result;
}

}  // namespace fingerprint
}  // namespace biometrics
}  // namespace hardware
}  // namespace android
}  // namespace aidl
