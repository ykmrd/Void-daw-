#pragma once
#include <vector>
#include <string>
#include <atomic>
#include <memory>

namespace void_daw {

struct ChannelStrip {
    std::string name;
    std::atomic<float> gain{1.0f};      // linear
    std::atomic<float> pan{0.0f};       // -1.0 left to +1.0 right
    std::atomic<bool> mute{false};
    std::atomic<bool> solo{false};
    
    // For future: insert chain, sends
};

class AudioMixer {
public:
    AudioMixer() = default;
    
    size_t addChannel(const std::string& name);
    ChannelStrip* getChannel(size_t index);
    
    // Process stereo buffer in-place. input[ch][sample]
    // Returns true if any solo is active
    bool process(float** output, const float* const* input, int numChannels, int numSamples);
    
    void setMasterGain(float gain);
    float getMasterGain() const;
    
private:
    std::vector<std::unique_ptr<ChannelStrip>> channels_;
    std::atomic<float> masterGain_{1.0f};
    
    bool anySoloActive() const;
};

} // namespace void_daw
