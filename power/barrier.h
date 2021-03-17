/*
 * SPDX-FileCopyrightText: 2012 The Android Open Source Project
 * SPDX-FileCopyrightText: 2012 NVIDIA CORPORATION
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef POWER_HAL_BARRIER_H
#define POWER_HAL_BARRIER_H

#include <stdint.h>
#include <sys/types.h>
#include <utils/threads.h>

typedef android::Mutex Mutex;
typedef android::Condition Condition;

class Barrier
{
public:
    inline Barrier() : state(CLOSED) { }
    inline ~Barrier() { }
    void open() {
        Mutex::Autolock _l(lock);
        state = OPENED;
        cv.broadcast();
    }
    void close() {
        Mutex::Autolock _l(lock);
        state = CLOSED;
    }
    void wait() const {
        Mutex::Autolock _l(lock);
        while (state == CLOSED) {
            cv.wait(lock);
        }
    }
private:
    enum { OPENED, CLOSED };
    mutable     Mutex       lock;
    mutable     Condition   cv;
    volatile    int         state;
};

#endif // POWER_HAL_BARRIER_H
