#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# Inherit common device specific configuration
$(call inherit-product, device/google/molly/device.mk)

# Inherit makefile to set shipping API level
$(call inherit-product, $(SRC_TARGET_DIR)/product/product_launched_with_k.mk)

# Inherit Google base ATV configuration
$(call inherit-product, device/google/atv/products/atv_base.mk)

# Inherit common Lineage configuration for tablets
$(call inherit-product, vendor/lineage/config/common_full_tv.mk)

# Boot Animation
TARGET_BOOTANIMATION_HALF_RES := true
TARGET_SCREEN_HEIGHT := 1080
TARGET_SCREEN_WIDTH := 1920

PRODUCT_NAME := lineage_molly
PRODUCT_DEVICE := molly
PRODUCT_BRAND := google
PRODUCT_MODEL := ADT-1
PRODUCT_MANUFACTURER := Google

PRODUCT_GMS_CLIENTID_BASE := android-google

# Device Fingerprint
BUILD_FINGERPRINT := google/molly/molly:5.0.2/LRX22G/1649326:user/release-keys

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRODUCT_NAME=molly \
    PRIVATE_BUILD_DESC="molly-user 5.0.2 LRX22G 1649326 release-keys"

# Inherit proprietary vendor
$(call inherit-product-if-exists, vendor/google/molly/molly-vendor.mk)
