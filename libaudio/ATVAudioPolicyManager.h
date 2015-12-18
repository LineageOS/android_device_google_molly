/*
 * SPDX-FileCopyrightText: 2014 The Android Open Source Project
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */


#include <stdint.h>
#include <sys/types.h>
#include <utils/Timers.h>
#include <utils/Errors.h>
#include <utils/KeyedVector.h>
#include <managerdefault/AudioPolicyManager.h>

#ifndef ANDROID_ATV_AUDIO_POLICY_MANAGER_H
#define ANDROID_ATV_AUDIO_POLICY_MANAGER_H

namespace android {

class ATVAudioPolicyManager: public AudioPolicyManager
{
public:
    ATVAudioPolicyManager(AudioPolicyClientInterface *clientInterface);
    virtual ~ATVAudioPolicyManager() {}

    virtual status_t setDeviceConnectionState(audio_devices_t device,
                                              audio_policy_dev_state_t state,
                                              const char *device_address,
                                              const char *device_name);

    virtual audio_devices_t getDeviceForInputSource(audio_source_t inputSource);
/*
protected:
    virtual float computeVolume(audio_stream_type_t stream,
                                int index,
                                audio_devices_t device);
*/
private:
    // Flag which indicates whether to record from the submix device.
    bool mForceSubmixInputSelection;
};

}  // namespace android
#endif  // ATV_ANDROID_AUDIO_POLICY_MANAGER_H
