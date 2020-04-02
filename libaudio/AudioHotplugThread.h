/*
 * SPDX-FileCopyrightText: 2012 The Android Open Source Project
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ANDROID_AUDIO_HOTPLUG_THREAD_H
#define ANDROID_AUDIO_HOTPLUG_THREAD_H

#include <utils/threads.h>

namespace android {

class AudioHotplugThread : public Thread {
  public:
    struct DeviceInfo {
        unsigned int pcmCard;
        unsigned int pcmDevice;
        unsigned int minSampleBits, maxSampleBits;
        unsigned int minChannelCount, maxChannelCount;
        unsigned int minSampleRate, maxSampleRate;
        bool valid;
        bool forVoiceRecognition;
    };

    class Callback {
      public:
        virtual ~Callback() {}
        virtual void onDeviceFound(const DeviceInfo& devInfo) = 0;
        virtual void onDeviceRemoved(unsigned int pcmCard, unsigned int pcmDevice) = 0;
    };

    AudioHotplugThread(Callback& callback);
    virtual ~AudioHotplugThread();

    bool        start();
    void        shutdown();

  private:
    static const char* kThreadName;
    static const char* kAlsaDeviceDir;
    static const char  kDeviceTypeCapture;
    static bool parseCaptureDeviceName(const char *name, unsigned int *pcmCard,
                                       unsigned int *pcmDevice);
    static bool getDeviceInfo(unsigned int pcmCard, unsigned int pcmDevice,
                              DeviceInfo* info);

    virtual bool threadLoop();

    void scanForDevice();

    Callback& mCallback;
    int mShutdownEventFD;
};

}; // namespace android

#endif  // ANDROID_AUDIO_HOTPLUG_THREAD_H
