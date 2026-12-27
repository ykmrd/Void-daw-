#pragma once
#include <atomic>
#include <cmath>

namespace void_daw {

// Fast noise gate optimized for metal guitars, bass, and drums.
// Uses a simple envelope follower with hysteresis.
class NoiseGate {
public:
    NoiseGate() = default;
    
    void setThreshold(float thresholdDb);
    void setAttack(float ms);
    void setRelease(float ms);
    void setHold(float ms);
    void setSampleRate(double sampleRate);
    
    // Process mono buffer in-place
    void process(float* buffer, int numSamples);
    
    bool isOpen() const { return open_.load(); }
    
private:
    void updateCoefficients();
    
    std::atomic<float> threshold_{0.01f};  // linear
    std::atomic<float> attackMs_{1.0f};
    std::atomic<float> releaseMs_{50.0f};
    std::atomic<float> holdMs_{20.0f};
    
    double sampleRate_{44100.0};
    float attackCoeff_{0.0f};
    float releaseCoeff_{0.0f};
    int holdSamples_{0};
    int holdCounter_{0};
    
    float envelope_{0.0f};
    std::atomic<bool> open_{false};
};

} // namespace void_daw
