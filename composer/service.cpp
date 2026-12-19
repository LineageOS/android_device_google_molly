/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "android.hardware.graphics.composer@2.1-service.molly"

#include <sched.h>

#include <android/hardware/graphics/composer/2.1/IComposer.h>
#include <binder/ProcessState.h>
#include <hidl/LegacySupport.h>
#include <hwbinder/ProcessState.h>
#include <log/log.h>

using android::hardware::defaultPassthroughServiceImplementation;
using android::hardware::graphics::composer::V2_1::IComposer;

/*
 * NVIDIA's HWC1 and gralloc expect to be driven from a single thread, as
 * SurfaceFlinger did before Treble. With several hwbinder threads the
 * composer HAL frees a destroyed layer's buffers while another thread is
 * inside the HWC, and both end up unregistering the same nvmap buffer.
 * Serve every composer call from one thread.
 */
int main() {
    android::hardware::ProcessState::initWithMmapSize((size_t)(32768));

    // the conventional HAL might start binder services
    android::ProcessState::initWithDriver("/dev/vndbinder");
    android::ProcessState::self()->setThreadPoolMaxThreadCount(4);
    android::ProcessState::self()->startThreadPool();

    // same as SF main thread
    struct sched_param param = {0};
    param.sched_priority = 2;
    if (sched_setscheduler(0, SCHED_FIFO | SCHED_RESET_ON_FORK, &param) != 0) {
        ALOGE("Couldn't set SCHED_FIFO: %d", errno);
    }

    return defaultPassthroughServiceImplementation<IComposer>(1);
}
