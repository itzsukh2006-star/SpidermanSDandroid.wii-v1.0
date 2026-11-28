#pragma once
#include <cstdint>
namespace SpiderWii {
struct WiiDiscHeader {
    char gameId[6];
    uint8_t discNumber;
    uint8_t discVersion;
    uint32_t wiiMagicWord;
    char gameTitle[64];
};
class WiiIsoReader {
public:
    WiiIsoReader() = default;
    ~WiiIsoReader();
    bool OpenFromFd(int dupFd);
    void Close();
    const WiiDiscHeader& GetHeader() const { return m_header; }
    bool ReadBytes(uint64_t offset, void* buffer, size_t size);
private:
    int m_fd = -1;
    WiiDiscHeader m_header{};
};
}
