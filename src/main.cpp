#include "engine/Mixer.h"
#include "dsp/NoiseGate.h"
#include "dsp/Distortion.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "VOID DAW Foundation - Engine Test\n";
    
    void_daw::AudioMixer mixer;
    auto ch1 = mixer.addChannel("Guitar L");
    auto ch2 = mixer.addChannel("Guitar R");
    
    if (auto* strip = mixer.getChannel(ch1)) {
        strip->gain.store(0.8f);
        strip->pan.store(-0.3f);
    }
    
    void_daw::NoiseGate gate;
    gate.setThreshold(-40.0f);
    gate.setSampleRate(48000.0);
    
    void_daw::Distortion dist;
    dist.setDrive(4.0f);
    dist.setMix(0.9f);
    
    std::cout << "Mixer channels: 2\n";
    std::cout << "NoiseGate and Distortion initialized.\n";
    std::cout << "Foundation ready for integration.\n";
    
    return 0;
}
