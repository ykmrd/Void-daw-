#pragma once
#include <atomic>
#include <cmath>

namespace void_daw {

// High-gain distortion/saturation tuned for extreme metal tones.
// Soft clipping with optional hard clip and tone control.
class Distortion {
public:
    Distortion() = default;
    
    void setDrive(float drive);          // 1.0 = unity, higher = more gain
    void setTone(float tone);            // 0.0 dark to 1.0 bright (simple tilt)
    void setMix(float mix);              // 0.0 dry to 1.0 wet
    void setHardClip(bool hard);
    
    void process(float* buffer, int numSamples);
    
private:
    std::atomic<float> drive_{2.0f};
    std::atomic<float> tone_{0.5f};
    std::atomic<float> mix_{1.0f};
    std::atomic<bool> hardClip_{false};
    
    float dc_{0.0f};  // simple DC blocker state
};

} // namespace void_daw
