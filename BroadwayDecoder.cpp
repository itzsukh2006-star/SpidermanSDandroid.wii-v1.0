#include "BroadwayDecoder.h"
namespace SpiderWii {
void BroadwayDecoder::Reset(uint32_t entryPoint) {
    m_state = BroadwayState{};
    m_state.pc = entryPoint;
    m_state.gpr[1] = 0x817FFFF0;
}
void BroadwayDecoder::StepInstruction() {
    uint32_t inst = m_mem.Read32(m_state.pc);
    uint32_t opcd = (inst >> 26) & 0x3F, rd = (inst >> 21) & 0x1F, ra = (inst >> 16) & 0x1F;
    int16_t simm = static_cast<int16_t>(inst & 0xFFFF);
    switch (opcd) {
        case 14: m_state.gpr[rd] = (ra == 0 ? 0 : m_state.gpr[ra]) + simm; m_state.pc += 4; break;
        case 15: m_state.gpr[rd] = (ra == 0 ? 0 : m_state.gpr[ra]) + (static_cast<int32_t>(simm) << 16); m_state.pc += 4; break;
        case 18: {
            int32_t li = (inst & 0x03FFFFFC);
            if (li & 0x02000000) li |= 0xFC000000;
            if (inst & 1) m_state.lr = m_state.pc + 4;
            m_state.pc = (inst & 2) ? static_cast<uint32_t>(li) : (m_state.pc + li);
            break;
        }
        case 32: m_state.gpr[rd] = m_mem.Read32((ra == 0 ? 0 : m_state.gpr[ra]) + simm); m_state.pc += 4; break;
        case 36: m_mem.Write32((ra == 0 ? 0 : m_state.gpr[ra]) + simm, m_state.gpr[rd]); m_state.pc += 4; break;
        default: m_state.pc += 4; break;
    }
}
}
