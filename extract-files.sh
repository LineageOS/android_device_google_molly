#!/bin/bash
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

set -e

DEVICE=molly
VENDOR=google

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

while [ "$1" != "" ]; do
    case $1 in
        -n | --no-cleanup )     CLEAN_VENDOR=false
                                ;;
        -k | --kang )           KANG="--kang"
                                ;;
        -s | --section )        shift
                                SECTION=$1
                                CLEAN_VENDOR=false
                                ;;
        * )                     SRC=$1
                                ;;
    esac
    shift
done

if [ -z "$SRC" ]; then
    SRC=adb
fi

PATCHELF_0_18="${PATCHELF_0_18:-patchelf}"

function blob_fixup() {
    case "${1}" in
        lib/libEGL_tegra_impl.so)
            sed -i -e 's/NvOsLibraryLoad/molly_m_libload/g' -e 's/libnvos\.so/libeglm.so/g' "${2}"
            ;;
        vendor/lib/libprotobuf-cpp-full-v23.so)
            "${PATCHELF_0_18}" --set-soname libprotobuf-cpp-full-v23.so "${2}"
            ;;
        vendor/lib/mediadrm/libwvdrmengine.so)
            "${PATCHELF_0_18}" --replace-needed libprotobuf-cpp-lite.so libprotobuf-cpp-full-v23.so "${2}"
            ;;
    esac
}

# Initialize the helper
setup_vendor "$DEVICE" "$VENDOR" "$LINEAGE_ROOT" false "$CLEAN_VENDOR"

extract "$MY_DIR"/proprietary-files.txt "$SRC" ${KANG} --section "${SECTION}"

BLOB_ROOT="$LINEAGE_ROOT"/vendor/"$VENDOR"/"$DEVICE"/proprietary

"$MY_DIR"/setup-makefiles.sh
