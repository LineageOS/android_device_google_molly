#!/bin/bash
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

set -e

DEVICE=molly
VENDOR=google

INITIAL_COPYRIGHT_YEAR=2020

# Load extract_utils and do some sanity checks
MY_DIR="${BASH_SOURCE%/*}"
if [[ ! -d "$MY_DIR" ]]; then MY_DIR="$PWD"; fi

LINEAGE_ROOT="$MY_DIR"/../../..

HELPER="$LINEAGE_ROOT"/vendor/lineage/build/tools/extract_utils.sh
if [ ! -f "$HELPER" ]; then
    echo "Unable to find helper script at $HELPER"
    exit 1
fi
. "$HELPER"

# Initialize the helper
setup_vendor "$DEVICE" "$VENDOR" "$LINEAGE_ROOT"

# Copyright headers and guards
write_headers

write_makefiles "$MY_DIR"/proprietary-files.txt true

cat << EOF >> "$ANDROIDMK"

EOF

# Finish
write_footers

# Mark LeanbackLauncher and TV as PRESIGNED
MAKEFILE_ROOT="$LINEAGE_ROOT"/vendor/"$VENDOR"/"$DEVICE"
sed -i '/LeanbackLauncher\/LeanbackLauncher.apk/{n;s/LOCAL_CERTIFICATE := platform/LOCAL_CERTIFICATE := PRESIGNED/}' "${MAKEFILE_ROOT}"/Android.mk
sed -i '/TV\/TV.apk/{n;s/LOCAL_CERTIFICATE := platform/LOCAL_CERTIFICATE := PRESIGNED/}' "${MAKEFILE_ROOT}"/Android.mk
find . -name "${MAKEFILE_ROOT}"/Android.mk -exec sed -i '/^LOCAL_MODULE_CLASS[[:space:]]*:= APPS/a LOCAL_DEX_PREOPT := false' {} +
