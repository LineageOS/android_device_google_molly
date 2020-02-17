#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_SHARED_LIBRARIES := liblog libcutils libutils libnvos
LOCAL_SRC_FILES := libeglm.c
LOCAL_MODULE := libeglm
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
