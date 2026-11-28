#include "GxFifo.h"
namespace SpiderWii {
void GxFifo::PushCommand(uint8_t opcode, uint32_t data) { (void)opcode; (void)data; ++m_cmdCount; }
}
