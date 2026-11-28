#include "EmulatorCore.h"
#include <cmath>
#include <chrono>
namespace SpiderWii {
EmulatorCore& EmulatorCore::Instance() { static EmulatorCore instance; return instance; }
bool EmulatorCore::BootIsoFromFd(int fd) {
    StopEmulation();
    if (!m_mem.Initialize() || !m_jit.Initialize() || !m_disc.OpenFromFd(fd)) return false;
    m_mem.Write32(0x80004000, 0x38600001);
    m_mem.Write32(0x80004004, 0x4BFFFFFC);
    m_cpu.Reset(0x80004000);
    m_dsp.Start();
    m_running = true;
    m_cpuThread = std::thread(&EmulatorCore::CpuThreadLoop, this);
    m_gpuThread = std::thread(&EmulatorCore::GpuThreadLoop, this);
    return true;
}
void EmulatorCore::AttachWindow(ANativeWindow* window) { m_window = window; if (m_window) m_renderer.InitSurface(m_window); }
void EmulatorCore::DetachWindow() {
    m_renderer.DestroySurface();
    if (m_window) { ANativeWindow_release(m_window); m_window = nullptr; }
}
void EmulatorCore::StopEmulation() {
    m_running = false;
    if (m_cpuThread.joinable()) m_cpuThread.join();
    if (m_gpuThread.joinable()) m_gpuThread.join();
    m_dsp.Stop(); m_disc.Close(); m_jit.Shutdown(); m_mem.Shutdown();
}
void EmulatorCore::SetInputState(uint32_t buttonMask, float stickX, float stickY, float irX, float irY) {
    m_buttons = buttonMask; m_stickX = stickX; m_stickY = stickY; m_irX = irX; m_irY = irY;
}
std::string EmulatorCore::GetStatusSummary() const {
    const auto& hdr = m_disc.GetHeader();
    return std::string("ID: ") + std::string(hdr.gameId, 6) + " | " + hdr.gameTitle;
}
void EmulatorCore::CpuThreadLoop() {
    while (m_running) {
        for (int i = 0; i < 50000; ++i) m_cpu.StepInstruction();
        m_gx.PushCommand(0x61, m_buttons);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void EmulatorCore::GpuThreadLoop() {
    float t = 0.0f;
    while (m_running) {
        t += 0.05f;
        m_renderer.RenderFrame(0.5f + 0.5f * std::sin(t));
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
}
