#pragma once
#include <cstdint>
#include <cstddef>
namespace SpiderWii {
class Arm64Jit {
public:
    static constexpr size_t CODE_CACHE_SIZE = 32 * 1024 * 1024;
    bool Initialize();
    void Shutdown();
    void ClearCache();
private:
    uint8_t* m_codeBuffer = nullptr;
};
}
