#pragma once
#include <cstdint>
#include <cstddef>

namespace SpiderWii {

class MemoryManager {
public:
    static constexpr size_t MEM1_SIZE = 24 * 1024 * 1024;
    static constexpr size_t MEM2_SIZE = 64 * 1024 * 1024;
    static constexpr size_t FASTMEM_WINDOW = 4ULL * 1024 * 1024 * 1024;

    MemoryManager() = default;
    ~MemoryManager();

    bool Initialize();
    void Shutdown();

    uint8_t* GetFastmemBase() const { return m_fastmemBase; }
    uint32_t Read32(uint32_t ppcAddr) const;
    void Write32(uint32_t ppcAddr, uint32_t value);
    void WriteBlock(uint32_t ppcAddr, const void* src, size_t size);

private:
    uint8_t* m_fastmemBase = nullptr;
    uint8_t* m_mem1 = nullptr;
    uint8_t* m_mem2 = nullptr;

    static uint32_t Swap32(uint32_t val) {
        return __builtin_bswap32(val);
    }
};

} // namespace SpiderWii
