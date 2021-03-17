/*
 * SPDX-FileCopyrightText: 2012 The Android Open Source Project
 * SPDX-FileCopyrightText: 2013 NVIDIA CORPORATION
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef POWER_HAL_UTILS_H
#define POWER_HAL_UTILS_H

#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <fcntl.h>
#include <dlfcn.h>

#include <utils/Log.h>
#include <cutils/properties.h>

/* sysfs utilities */
void sysfs_write(const char *path, const char *s);
void sysfs_write_int(const char *path, int value);
void sysfs_read(const char *path, char *s, int size);
bool sysfs_exists(const char *path);

/* Property utilities */
bool get_property_bool(const char *key, bool default_value);
void set_property_int(const char *key, int value);
void set_property_int(const char *key, int value);

#endif  // POWER_HAL_UTILS_H
