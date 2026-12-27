#include "SipowiczDSP.h"

// Example host wrapper binding DAW parameters to the Sipowicz engine:
struct SipowiczPluginState {
    SipowiczAudio::SipowiczDSP dsp;

    // The 4 Interrogation Knobs (Normalized 0.0 -> 1.0)
    float interrogation = 0.5f; // Maps to 0 to +24 dB
    float roughUp = 0.2f;       // Maps to 0 to 100% diode clip
    float shortFuse = 0.0f;     // Maps to -12 to 0 dBFS ceiling
    float tears = 0.75f;        // Maps to Wet/Dry mix

    void updateParameters() {
        dsp.setInterrogationLevel(interrogation * 24.0f);
        dsp.setRoughUp(roughUp);
        dsp.setShortFuse(-12.0f * (1.0f - shortFuse));
        dsp.setTears(tears);
    }

    void processBlock(float* left, float* right, int numSamples) {
        updateParameters();
        dsp.process(left, right, numSamples);
    }
};