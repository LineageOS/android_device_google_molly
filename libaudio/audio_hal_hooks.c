/*
 * SPDX-FileCopyrightText: 2011 The Android Open Source Project
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <hardware/hardware.h>
#include <hardware/audio.h>

extern int atv_audiodev_open(const hw_module_t*, const char*, hw_device_t**);

static struct hw_module_methods_t hal_module_methods = {
    .open = atv_audiodev_open,
};

struct audio_module HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = AUDIO_MODULE_API_VERSION_0_1,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = AUDIO_HARDWARE_MODULE_ID,
        .name = "Audio HW HAL",
        .author = "The Android Open Source Project",
        .methods = &hal_module_methods,
    },
};
