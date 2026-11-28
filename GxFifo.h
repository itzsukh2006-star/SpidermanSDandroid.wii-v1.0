#pragma once
#include <cstdint>
namespace SpiderWii {
class GxFifo {
public:
    void PushCommand(uint8_t opcode, uint32_t data);
    uint64_t GetProcessedCommands() const { return m_cmdCount; }
private:
    uint64_t m_cmdCount = 0;
};
}
