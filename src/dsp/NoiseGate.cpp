#include "NoiseGate.h"
#include <algorithm>

namespace void_daw {

void NoiseGate::setThreshold(float thresholdDb) {
    threshold_.store(std::pow(10.0f, thresholdDb / 20.0f));
}

void NoiseGate::setAttack(float ms) {
    attackMs_.store(std::max(0.1f, ms));
    updateCoefficients();
}

void NoiseGate::setRelease(float ms) {
    releaseMs_.store(std::max(1.0f, ms));
    updateCoefficients();
}

void NoiseGate::setHold(float ms) {
    holdMs_.store(std::max(0.0f, ms));
    updateCoefficients();
}

void NoiseGate::setSampleRate(double sampleRate) {
    sampleRate_ = sampleRate;
    updateCoefficients();
}

void NoiseGate::updateCoefficients() {
    const float attack = attackMs_.load();
    const float release = releaseMs_.load();
    const float hold = holdMs_.load();
    
    attackCoeff_ = std::exp(-1.0f / (0.001f * attack * static_cast<float>(sampleRate_)));
    releaseCoeff_ = std::exp(-1.0f / (0.001f * release * static_cast<float>(sampleRate_)));
    holdSamples_ = static_cast<int>(0.001f * hold * sampleRate_);
}

void NoiseGate::process(float* buffer, int numSamples) {
    const float thresh = threshold_.load();
    
    for (int i = 0; i < numSamples; ++i) {
        const float absSample = std::abs(buffer[i]);
        
        // Envelope follower
        if (absSample > envelope_) {
            envelope_ = attackCoeff_ * envelope_ + (1.0f - attackCoeff_) * absSample;
        } else {
            envelope_ = releaseCoeff_ * envelope_ + (1.0f - releaseCoeff_) * absSample;
        }
        
        bool shouldOpen = envelope_ > thresh;
        
        if (shouldOpen) {
            holdCounter_ = holdSamples_;
            open_.store(true);
        } else if (holdCounter_ > 0) {
            --holdCounter_;
            open_.store(true);
        } else {
            open_.store(false);
        }
        
        if (!open_.load()) {
            buffer[i] = 0.0f;
        }
    }
}

} // namespace void_daw
