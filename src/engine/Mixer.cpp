#include "Mixer.h"
#include <algorithm>
#include <cmath>

namespace void_daw {

size_t AudioMixer::addChannel(const std::string& name) {
    auto channel = std::make_unique<ChannelStrip>();
    channel->name = name;
    channels_.push_back(std::move(channel));
    return channels_.size() - 1;
}

ChannelStrip* AudioMixer::getChannel(size_t index) {
    if (index >= channels_.size()) return nullptr;
    return channels_[index].get();
}

bool AudioMixer::anySoloActive() const {
    for (const auto& ch : channels_) {
        if (ch->solo.load()) return true;
    }
    return false;
}

bool AudioMixer::process(float** output, const float* const* input, int numChannels, int numSamples) {
    const bool soloActive = anySoloActive();
    const float master = masterGain_.load();
    
    // Clear output
    for (int ch = 0; ch < numChannels; ++ch) {
        std::fill(output[ch], output[ch] + numSamples, 0.0f);
    }
    
    for (size_t i = 0; i < channels_.size() && i < static_cast<size_t>(numChannels); ++i) {
        auto* strip = channels_[i].get();
        if (strip->mute.load()) continue;
        if (soloActive && !strip->solo.load()) continue;
        
        const float gain = strip->gain.load();
        const float pan = strip->pan.load();
        
        // Constant power pan
        const float panL = std::cos((pan + 1.0f) * 0.25f * 3.14159265f);
        const float panR = std::sin((pan + 1.0f) * 0.25f * 3.14159265f);
        
        const float* in = input[i];
        for (int s = 0; s < numSamples; ++s) {
            const float sample = in[s] * gain * master;
            output[0][s] += sample * panL;
            if (numChannels > 1) {
                output[1][s] += sample * panR;
            }
        }
    }
    
    return soloActive;
}

void AudioMixer::setMasterGain(float gain) {
    masterGain_.store(std::max(0.0f, gain));
}

float AudioMixer::getMasterGain() const {
    return masterGain_.load();
}

} // namespace void_daw
