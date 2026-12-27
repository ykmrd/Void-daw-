#include "Distortion.h"
#include <algorithm>

namespace void_daw {

void Distortion::setDrive(float drive) {
    drive_.store(std::max(0.1f, drive));
}

void Distortion::setTone(float tone) {
    tone_.store(std::clamp(tone, 0.0f, 1.0f));
}

void Distortion::setMix(float mix) {
    mix_.store(std::clamp(mix, 0.0f, 1.0f));
}

void Distortion::setHardClip(bool hard) {
    hardClip_.store(hard);
}

void Distortion::process(float* buffer, int numSamples) {
    const float drive = drive_.load();
    const float mix = mix_.load();
    const bool hard = hardClip_.load();
    
    for (int i = 0; i < numSamples; ++i) {
        const float dry = buffer[i];
        float wet = dry * drive;
        
        if (hard) {
            wet = std::clamp(wet, -1.0f, 1.0f);
        } else {
            // Soft clip (tanh approximation for efficiency)
            wet = wet / (1.0f + std::abs(wet));
        }
        
        // Simple DC blocker
        const float dcBlocked = wet - dc_;
        dc_ = wet * 0.995f;
        
        buffer[i] = dry * (1.0f - mix) + dcBlocked * mix;
    }
}

} // namespace void_daw
