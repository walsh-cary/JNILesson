//
// Created by Cary Walsh on 3/9/26.
//
#include <jni.h>
#include <android/bitmap.h>
#include <android/log.h>

#define LOG_TAG "NativeLib"
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern "C" JNIEXPORT void JNICALL
Java_com_walsh_jnilesson_data_NativeProcessor_convertToGray(
        JNIEnv* env,
        jobject thiz,
        jobject bitmap) {

    AndroidBitmapInfo info;
    void* pixels;
    int ret;

    // 1. Get Bitmap info
    if ((ret = AndroidBitmap_getInfo(env, bitmap, &info)) < 0) {
        LOGE("AndroidBitmap_getInfo() failed ! error=%d", ret);
        return;
    }

    // 2. Lock pixels to get the pointer
    if ((ret = AndroidBitmap_lockPixels(env, bitmap, &pixels)) < 0) {
        LOGE("AndroidBitmap_lockPixels() failed ! error=%d", ret);
        return;
    }

    // 3. Process pixels (assuming RGBA_8888)
    for (int y = 0; y < info.height; y++) {
        auto* line = (uint32_t*)pixels;
        for (int x = 0; x < info.width; x++) {
            uint32_t rgba = line[x];

            // Extract channels
            uint8_t r = rgba & 0xFF;
            uint8_t g = (rgba >> 8) & 0xFF;
            uint8_t b = (rgba >> 16) & 0xFF;
            uint8_t a = (rgba >> 24) & 0xFF;

            // Simple grayscale average
            uint8_t gray = (r + g + b) / 3;

            // Reassemble
            line[x] = (a << 24) | (gray << 16) | (gray << 8) | gray;
        }
        pixels = (char*)pixels + info.stride;
    }

    // 4. Unlock pixels
    AndroidBitmap_unlockPixels(env, bitmap);
}
