/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Stand-in for the stock libnvcpl.so. Its functions query the "nvcpl"
 * binder service, which is not shipped, through an android::Parcel
 * sized for Lollipop. The larger Parcel of newer releases overruns that
 * stack slot. Every query fails without the service, so fail them all
 * here with the error the stock library returns.
 */

#define NV_CPL_ERR_NOT_FOUND 0x30006

#define STUB(name) \
    int name(void) { return NV_CPL_ERR_NOT_FOUND; }

STUB(NvCplGetAppProfileSetting3DVStruct)
STUB(NvCplGetAppProfileSettingInt)
STUB(NvCplGetAppProfileSettingString)
