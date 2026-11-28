#pragma once
#include <aaudio/AAudio.h>
namespace SpiderWii {
class DspHle {
public:
    bool Start();
    void Stop();
private:
    AAudioStream* m_stream = nullptr;
};
}
