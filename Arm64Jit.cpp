#include "Arm64Jit.h"
#include <sys/mman.h>
namespace SpiderWii {
bool Arm64Jit::Initialize() {
    void* buf = mmap(nullptr, CODE_CACHE_SIZE, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (buf == MAP_FAILED) return false;
    m_codeBuffer = static_cast<uint8_t*>(buf);
    return true;
}
void Arm64Jit::Shutdown() { if (m_codeBuffer) { munmap(m_codeBuffer, CODE_CACHE_SIZE); m_codeBuffer = nullptr; } }
void Arm64Jit::ClearCache() {
    if (m_codeBuffer) __builtin___clear_cache(reinterpret_cast<char*>(m_codeBuffer), reinterpret_cast<char*>(m_codeBuffer + CODE_CACHE_SIZE));
}
}
