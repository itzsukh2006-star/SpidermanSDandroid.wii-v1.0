package com.spiderwii.emu
import android.view.Surface
object NativeBridge {
    init { System.loadLibrary("spiderwii_core") }
    external fun nativeBootIso(fd: Int): Boolean
    external fun nativeSetSurface(surface: Surface?)
    external fun nativeUpdateInput(buttons: Int, stickX: Float, stickY: Float, irX: Float, irY: Float)
    external fun nativeGetGameInfo(): String
    external fun nativeStop()
}
