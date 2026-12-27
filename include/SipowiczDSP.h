#pragma once

#include <cmath>
#include <algorithm>

namespace SipowiczAudio {

class SipowiczDSP {
public:
    SipowiczDSP() = default;
    ~SipowiczDSP() = default;

    // Parameter Setters matching your PluginProcessor
    void setInterrogationLevel(float gainDb) {
        // Convert dB to linear gain multiplier
        m_drive = std::pow(10.0f, gainDb / 20.0f);
    }

    void setRoughUp(float amount) {
        m_roughUp = std::clamp(amount, 0.0f, 1.0f);
    }

    void setShortFuse(float thresholdDb) {
        m_shortFuseThreshold = std::pow(10.0f, thresholdDb / 20.0f);
    }

    void setTears(float wetDry) {
        m_tears = std::clamp(wetDry, 0.0f, 1.0f);
    }

    // Audio Buffer Processor (Stereo)
    void process(float* left, float* right, int numSamples) {
        for (int i = 0; i < numSamples; ++i) {
            if (left)  left[i]  = processSample(left[i]);
            if (right) right[i] = processSample(right[i]);
        }
    }

    // Individual sample waveshaping (Asymmetric vacuum tube + diode clipper)
    float processSample(float input) {
        float dry = input;

        // 1. Interrogation: Input Drive
        float driven = input * m_drive;

        // 2. Rough Up: Asymmetric soft saturation (tanh with even-harmonic bias)
        float saturated = std::tanh(driven + (m_roughUp * 0.2f * driven * driven));

        // 3. Short Fuse: Hard Diode clipping limit
        float clipped = std::clamp(saturated, -m_shortFuseThreshold, m_shortFuseThreshold);

        // 4. Tears: Wet / Dry blend
        return (dry * (1.0f - m_tears)) + (clipped * m_tears);
    }

private:
    float m_drive = 1.0f;
    float m_roughUp = 0.2f;
    float m_shortFuseThreshold = 1.0f;
    float m_tears = 0.75f;
};

} // namespace SipowiczAudio
