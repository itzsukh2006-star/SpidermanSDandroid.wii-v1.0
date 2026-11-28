#include "MemoryManager.h"
#include <sys/mman.h>
#include <cstring>
#include <android/log.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "SpiderWii-Mem", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "SpiderWii-Mem", __VA_ARGS__)
namespace SpiderWii {
MemoryManager::~MemoryManager() { Shutdown(); }
bool MemoryManager::Initialize() {
    void* base = mmap(nullptr, FASTMEM_WINDOW, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (base == MAP_FAILED) { LOGE("Failed to reserve 4GB fastmem window"); return false; }
    m_fastmemBase = static_cast<uint8_t*>(base);
    m_mem1 = static_cast<uint8_t*>(mmap(m_fastmemBase + 0x80000000ULL, MEM1_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0));
    m_mem2 = static_cast<uint8_t*>(mmap(m_fastmemBase + 0x90000000ULL, MEM2_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0));
    if (m_mem1 == MAP_FAILED || m_mem2 == MAP_FAILED) { LOGE("Failed to map Wii MEM1/MEM2"); Shutdown(); return false; }
    LOGI("Mapped Wii MEM1 (24MB) and MEM2 (64MB)");
    return true;
}
void MemoryManager::Shutdown() {
    if (m_fastmemBase) { munmap(m_fastmemBase, FASTMEM_WINDOW); m_fastmemBase = nullptr; m_mem1 = nullptr; m_mem2 = nullptr; }
}
uint32_t MemoryManager::Read32(uint32_t ppcAddr) const { return Swap32(*reinterpret_cast<const uint32_t*>(m_fastmemBase + ppcAddr)); }
void MemoryManager::Write32(uint32_t ppcAddr, uint32_t value) { *reinterpret_cast<uint32_t*>(m_fastmemBase + ppcAddr) = Swap32(value); }
void MemoryManager::WriteBlock(uint32_t ppcAddr, const void* src, size_t size) { std::memcpy(m_fastmemBase + ppcAddr, src, size); }
}
