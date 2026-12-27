#include "PluginHost.h"

namespace void_daw {

void StubPluginHost::scanPaths(const std::vector<std::string>& /*paths*/) {
    // Placeholder: real implementation will scan for .vst3 bundles
}

std::unique_ptr<PluginInstance> StubPluginHost::createInstance(const std::string& /*identifier*/) {
    // Placeholder: return real VST3 instance later
    return nullptr;
}

std::vector<std::string> StubPluginHost::getAvailablePlugins() const {
    return {};
}

} // namespace void_daw
