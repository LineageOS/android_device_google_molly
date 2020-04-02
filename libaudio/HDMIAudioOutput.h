/*
 * SPDX-FileCopyrightText: 2014 The Android Open Source Project
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ANDROID_HDMI_AUDIO_OUTPUT_H
#define ANDROID_HDMI_AUDIO_OUTPUT_H

#include <hardware/audio.h>

#include "AudioOutput.h"

namespace android {

class AudioStreamOut;

class HDMIAudioOutput : public AudioOutput {
  public:
                        HDMIAudioOutput();
    virtual            ~HDMIAudioOutput();
    virtual status_t    setupForStream(const AudioStreamOut& stream);
    virtual const char* getOutputName() { return "HDMI"; }
    static  uint32_t    classDevMask() { return AUDIO_DEVICE_OUT_AUX_DIGITAL; }
    virtual uint32_t    devMask() const { return classDevMask(); }
    virtual void        dump(String8& result);

protected:
    virtual void        applyPendingVolParams();
    void                setChannelStatusToCompressed(bool compressed);
};

}  // namespace android
#endif  // ANDROID_HDMI_AUDIO_OUTPUT_H
