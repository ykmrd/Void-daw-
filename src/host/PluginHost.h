#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace void_daw {

// Abstract plugin interface. Concrete VST3 implementation will live elsewhere.
class PluginInstance {
public:
    virtual ~PluginInstance() = default;
    
    virtual bool process(float** outputs, const float* const* inputs, int numChannels, int numSamples) = 0;
    virtual void setParameter(int index, float value) = 0;
    virtual float getParameter(int index) const = 0;
    virtual int getNumParameters() const = 0;
    virtual std::string getName() const = 0;
    virtual void setSampleRate(double sampleRate) = 0;
    virtual void setBlockSize(int blockSize) = 0;
};

// Plugin host manager. Handles scanning, loading, and lifetime.
class PluginHost {
public:
    PluginHost() = default;
    virtual ~PluginHost() = default;
    
    // Scan directories for plugins (VST3 primarily)
    virtual void scanPaths(const std::vector<std::string>& paths) = 0;
    
    // Create an instance by unique ID or name
    virtual std::unique_ptr<PluginInstance> createInstance(const std::string& identifier) = 0;
    
    // List available plugins
    virtual std::vector<std::string> getAvailablePlugins() const = 0;
};

// Stub implementation for development. Real VST3 host to be implemented.
class StubPluginHost : public PluginHost {
public:
    void scanPaths(const std::vector<std::string>& paths) override;
    std::unique_ptr<PluginInstance> createInstance(const std::string& identifier) override;
    std::vector<std::string> getAvailablePlugins() const override;
};

} // namespace void_daw
