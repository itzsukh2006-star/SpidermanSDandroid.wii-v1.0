#include <jni.h>
#include <android/native_window_jni.h>
#include "../core/EmulatorCore.h"
using namespace SpiderWii;
extern "C" {
JNIEXPORT jboolean JNICALL Java_com_spiderwii_emu_NativeBridge_nativeBootIso(JNIEnv*, jobject, jint fd) {
    return EmulatorCore::Instance().BootIsoFromFd(fd) ? JNI_TRUE : JNI_FALSE;
}
JNIEXPORT void JNICALL Java_com_spiderwii_emu_NativeBridge_nativeSetSurface(JNIEnv* env, jobject, jobject surface) {
    if (surface != nullptr) EmulatorCore::Instance().AttachWindow(ANativeWindow_fromSurface(env, surface));
    else EmulatorCore::Instance().DetachWindow();
}
JNIEXPORT void JNICALL Java_com_spiderwii_emu_NativeBridge_nativeUpdateInput(JNIEnv*, jobject, jint buttons, jfloat stickX, jfloat stickY, jfloat irX, jfloat irY) {
    EmulatorCore::Instance().SetInputState(static_cast<uint32_t>(buttons), stickX, stickY, irX, irY);
}
JNIEXPORT jstring JNICALL Java_com_spiderwii_emu_NativeBridge_nativeGetGameInfo(JNIEnv* env, jobject) {
    return env->NewStringUTF(EmulatorCore::Instance().GetStatusSummary().c_str());
}
JNIEXPORT void JNICALL Java_com_spiderwii_emu_NativeBridge_nativeStop(JNIEnv*, jobject) {
    EmulatorCore::Instance().StopEmulation();
}
}
