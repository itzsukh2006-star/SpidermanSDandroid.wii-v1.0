#pragma once
#include <cstdint>
#include "../memory/MemoryManager.h"
namespace SpiderWii {
struct BroadwayState {
    uint32_t gpr[32]{};
    double fpr[32]{};
    uint32_t pc = 0x80004000;
    uint32_t lr = 0, ctr = 0, cr = 0, xer = 0;
};
class BroadwayDecoder {
public:
    explicit BroadwayDecoder(MemoryManager& mem) : m_mem(mem) {}
    void Reset(uint32_t entryPoint);
    void StepInstruction();
    BroadwayState& State() { return m_state; }
private:
    MemoryManager& m_mem;
    BroadwayState m_state{};
};
}
