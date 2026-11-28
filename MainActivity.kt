package com.spiderwii.emu
import android.graphics.Color
import android.os.Bundle
import android.view.Gravity
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.widget.Button
import android.widget.FrameLayout
import android.widget.TextView
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import com.spiderwii.emu.input.MotionSensorManager
import com.spiderwii.emu.input.WiiOverlayView
import com.spiderwii.emu.storage.IsoSafPicker
class MainActivity : AppCompatActivity(), SurfaceHolder.Callback {
    private lateinit var statusText: TextView
    private lateinit var motionSensors: MotionSensorManager
    private val pickIsoLauncher = registerForActivityResult(ActivityResultContracts.OpenDocument()) { uri ->
        uri?.let {
            val fd = IsoSafPicker.detachNativeFd(this, it)
            if (fd >= 0 && NativeBridge.nativeBootIso(fd)) statusText.text = "Running: ${NativeBridge.nativeGetGameInfo()}"
            else statusText.text = "Error: Invalid Wii ISO"
        }
    }
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val root = FrameLayout(this)
        val surfaceView = SurfaceView(this).apply { holder.addCallback(this@MainActivity) }
        val overlayView = WiiOverlayView(this)
        statusText = TextView(this).apply {
            text = "SpiderWii Core Ready — Select Spider-Man Wii ISO"
            setTextColor(Color.WHITE); setBackgroundColor(Color.argb(160, 0, 0, 0)); setPadding(24, 16, 24, 16)
        }
        val loadBtn = Button(this).apply { text = "Load Wii ISO"; setOnClickListener { pickIsoLauncher.launch(arrayOf("*/*")) } }
        val topBar = FrameLayout(this).apply {
            addView(statusText, FrameLayout.LayoutParams(FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT, Gravity.START))
            addView(loadBtn, FrameLayout.LayoutParams(FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT, Gravity.END))
        }
        root.addView(surfaceView); root.addView(overlayView)
        root.addView(topBar, FrameLayout.LayoutParams(FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.WRAP_CONTENT, Gravity.TOP))
        setContentView(root)
        motionSensors = MotionSensorManager(this) { NativeBridge.nativeUpdateInput(0x0010, 0f, 0f, 0.5f, 0.5f) }
    }
    override fun onResume() { super.onResume(); motionSensors.start() }
    override fun onPause() { super.onPause(); motionSensors.stop() }
    override fun surfaceCreated(holder: SurfaceHolder) { NativeBridge.nativeSetSurface(holder.surface) }
    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) = Unit
    override fun surfaceDestroyed(holder: SurfaceHolder) { NativeBridge.nativeSetSurface(null) }
    override fun onDestroy() { super.onDestroy(); NativeBridge.nativeStop() }
}
