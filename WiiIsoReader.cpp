#include "WiiIsoReader.h"
#include <unistd.h>
#include <cstring>
#include <android/log.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "SpiderWii-Disc", __VA_ARGS__)
namespace SpiderWii {
WiiIsoReader::~WiiIsoReader() { Close(); }
bool WiiIsoReader::OpenFromFd(int dupFd) {
    Close();
    m_fd = dupFd;
    if (m_fd < 0) return false;
    uint8_t rawHeader[0x100]{};
    if (!ReadBytes(0, rawHeader, sizeof(rawHeader))) return false;
    std::memcpy(m_header.gameId, rawHeader, 6);
    m_header.discNumber = rawHeader[6];
    m_header.discVersion = rawHeader[7];
    uint32_t magic = 0;
    std::memcpy(&magic, rawHeader + 0x18, 4);
    m_header.wiiMagicWord = __builtin_bswap32(magic);
    std::memcpy(m_header.gameTitle, rawHeader + 0x20, 64);
    m_header.gameTitle[63] = '\0';
    LOGI("Loaded ISO: ID=%.6s | Title=%s", m_header.gameId, m_header.gameTitle);
    return true;
}
void WiiIsoReader::Close() { if (m_fd >= 0) { close(m_fd); m_fd = -1; } }
bool WiiIsoReader::ReadBytes(uint64_t offset, void* buffer, size_t size) {
    if (m_fd < 0) return false;
    return pread64(m_fd, buffer, size, static_cast<off64_t>(offset)) == static_cast<ssize_t>(size);
}
}
