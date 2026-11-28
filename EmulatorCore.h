#pragma once
#include <atomic>
#include <thread>
#include <string>
#include <android/native_window.h>
#include "../memory/MemoryManager.h"
#include "../cpu/BroadwayDecoder.h"
#include "../cpu/Arm64Jit.h"
#include "../gpu/VulkanRenderer.h"
#include "../gpu/GxFifo.h"
#include "../audio/DspHle.h"
#include "../disc/WiiIsoReader.h"
namespace SpiderWii {
class EmulatorCore {
public:
    static EmulatorCore& Instance();
    bool BootIsoFromFd(int fd);
    void AttachWindow(ANativeWindow* window);
    void DetachWindow();
    void StopEmulation();
    void SetInputState(uint32_t buttonMask, float stickX, float stickY, float irX, float irY);
    std::string GetStatusSummary() const;
private:
    EmulatorCore() : m_cpu(m_mem) {}
    void CpuThreadLoop();
    void GpuThreadLoop();
    MemoryManager m_mem;
    BroadwayDecoder m_cpu;
    Arm64Jit m_jit;
    VulkanRenderer m_renderer;
    GxFifo m_gx;
    DspHle m_dsp;
    WiiIsoReader m_disc;
    ANativeWindow* m_window = nullptr;
    std::atomic<bool> m_running{false};
    std::thread m_cpuThread, m_gpuThread;
    uint32_t m_buttons = 0;
    float m_stickX = 0.0f, m_stickY = 0.0f, m_irX = 0.5f, m_irY = 0.5f;
};
}
