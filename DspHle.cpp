#include "DspHle.h"
#include <cstring>
namespace SpiderWii {
static aaudio_data_callback_result_t AudioCallback(AAudioStream*, void*, void* audioData, int32_t numFrames) {
    std::memset(audioData, 0, static_cast<size_t>(numFrames) * 2 * sizeof(int16_t));
    return AAUDIO_CALLBACK_RESULT_CONTINUE;
}
bool DspHle::Start() {
    AAudioStreamBuilder* builder = nullptr;
    if (AAudio_createStreamBuilder(&builder) != AAUDIO_OK) return false;
    AAudioStreamBuilder_setSampleRate(builder, 48000);
    AAudioStreamBuilder_setChannelCount(builder, 2);
    AAudioStreamBuilder_setFormat(builder, AAUDIO_FORMAT_PCM_I16);
    AAudioStreamBuilder_setPerformanceMode(builder, AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);
    AAudioStreamBuilder_setDataCallback(builder, AudioCallback, nullptr);
    aaudio_result_t res = AAudioStreamBuilder_openStream(builder, &m_stream);
    AAudioStreamBuilder_delete(builder);
    if (res != AAUDIO_OK) return false;
    return AAudioStream_requestStart(m_stream) == AAUDIO_OK;
}
void DspHle::Stop() {
    if (m_stream) { AAudioStream_requestStop(m_stream); AAudioStream_close(m_stream); m_stream = nullptr; }
}
}
