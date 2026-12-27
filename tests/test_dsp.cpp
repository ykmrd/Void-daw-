#include "../src/dsp/NoiseGate.h"
#include "../src/dsp/Distortion.h"
#include "../src/engine/Mixer.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

void testNoiseGate() {
    void_daw::NoiseGate gate;
    gate.setSampleRate(48000.0);
    gate.setThreshold(-20.0f);
    gate.setAttack(1.0f);
    gate.setRelease(50.0f);
    
    std::vector<float> buffer(512, 0.0f);
    // Silence should be gated
    gate.process(buffer.data(), static_cast<int>(buffer.size()));
    for (float s : buffer) {
        assert(s == 0.0f);
    }
    
    // Loud signal should pass
    std::fill(buffer.begin(), buffer.end(), 0.5f);
    gate.process(buffer.data(), static_cast<int>(buffer.size()));
    // After attack it should be open (simplified check)
    assert(gate.isOpen() || buffer.back() != 0.0f);
    
    std::cout << "NoiseGate test passed\n";
}

void testDistortion() {
    void_daw::Distortion dist;
    dist.setDrive(2.0f);
    dist.setMix(1.0f);
    
    std::vector<float> buffer = {0.1f, 0.5f, 1.0f, -0.5f};
    dist.process(buffer.data(), static_cast<int>(buffer.size()));
    
    // Output should be finite and within reasonable range
    for (float s : buffer) {
        assert(std::isfinite(s));
        assert(std::abs(s) <= 2.0f);
    }
    
    std::cout << "Distortion test passed\n";
}

void testMixer() {
    void_daw::AudioMixer mixer;
    mixer.addChannel("Test");
    
    std::vector<float> inputData(256, 0.5f);
    const float* inputs[1] = {inputData.data()};
    
    std::vector<float> outL(256), outR(256);
    float* outputs[2] = {outL.data(), outR.data()};
    
    mixer.process(outputs, inputs, 2, 256);
    
    // Should have some output
    float sum = 0.0f;
    for (float s : outL) sum += std::abs(s);
    assert(sum > 0.0f);
    
    std::cout << "Mixer test passed\n";
}

int main() {
    testNoiseGate();
    testDistortion();
    testMixer();
    std::cout << "All tests passed.\n";
    return 0;
}
