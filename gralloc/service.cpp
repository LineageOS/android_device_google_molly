/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "android.hardware.graphics.allocator@2.0-service.molly"

#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>
#include <utility>

#include <allocator-passthrough/2.0/GrallocLoader.h>
#include <allocator-passthrough/2.0/Gralloc0Hal.h>
#include <hidl/HidlTransportSupport.h>
#include <hwbinder/ProcessState.h>
#include <log/log.h>

using android::hardware::configureRpcThreadpool;
using android::hardware::joinRpcThreadpool;
using android::hardware::graphics::allocator::V2_0::IAllocator;
using android::hardware::graphics::allocator::V2_0::passthrough::GrallocLoader;
using android::hardware::graphics::allocator::V2_0::passthrough::Gralloc0Hal;

namespace {

/*
 * The stock gralloc hands out buffers that importers look up by their nvmap
 * id. Once the allocator frees its handle the id is gone, and an importer
 * that has not looked it up yet fails to register the buffer. Free buffers
 * only after importers have had time to take their own reference.
 */
constexpr auto kFreeDelay = std::chrono::seconds(1);

class DeferredFreeGralloc0Hal : public Gralloc0Hal {
  public:
    DeferredFreeGralloc0Hal() { std::thread(&DeferredFreeGralloc0Hal::freeLoop, this).detach(); }

    void freeBuffers(const std::vector<const native_handle_t*>& buffers) override {
        auto deadline = std::chrono::steady_clock::now() + kFreeDelay;

        std::lock_guard<std::mutex> lock(mMutex);
        for (auto buffer : buffers) mPending.emplace_back(deadline, buffer);
        mCondition.notify_one();
    }

  private:
    using Clock = std::chrono::steady_clock;

    void freeLoop() {
        std::unique_lock<std::mutex> lock(mMutex);
        while (true) {
            if (mPending.empty()) {
                mCondition.wait(lock);
                continue;
            }

            auto deadline = mPending.front().first;
            if (Clock::now() < deadline) {
                mCondition.wait_until(lock, deadline);
                continue;
            }

            const native_handle_t* buffer = mPending.front().second;
            mPending.pop_front();

            lock.unlock();
            Gralloc0Hal::freeBuffers({buffer});
            lock.lock();
        }
    }

    std::mutex mMutex;
    std::condition_variable mCondition;
    std::deque<std::pair<Clock::time_point, const native_handle_t*>> mPending;
};

}  // namespace

int main() {
    android::hardware::ProcessState::initWithMmapSize((size_t)(32768));
    configureRpcThreadpool(4, true /* callerWillJoin */);

    const hw_module_t* module = GrallocLoader::loadModule();
    if (!module) {
        ALOGE("failed to load gralloc module");
        return 1;
    }

    auto hal = std::make_unique<DeferredFreeGralloc0Hal>();
    if (!hal->initWithModule(module)) {
        ALOGE("failed to initialize gralloc HAL");
        return 1;
    }

    android::sp<IAllocator> allocator = GrallocLoader::createAllocator(std::move(hal));
    if (allocator == nullptr || allocator->registerAsService() != android::OK) {
        ALOGE("failed to register allocator service");
        return 1;
    }

    joinRpcThreadpool();
    return 1;
}
