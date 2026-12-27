# VOID DAW Architecture

## Overview
Professional Windows DAW focused on deathcore, metalcore, slam, grindcore, and extreme metal production.

## Design Principles
- Real-time safe audio processing
- Modular components that can be developed in parallel
- Low latency, high efficiency under dense metal mixes
- Clear separation between engine, DSP, hosting, and UI

## Current Modules (Grok Foundation)

### Mixing Console (`src/engine/Mixer`)
- Channel strips with gain, pan, mute, solo
- Master bus summing
- Designed for extension with sends, buses, and automation

### DSP Processors (`src/dsp/`)
- **NoiseGate**: Fast, transparent gate tuned for metal guitars/bass/drums
- **Distortion**: High-gain saturation with tone control for extreme metal

### Plugin Architecture (`src/host/PluginHost`)
- Abstract interface for VST3 (and future formats)
- Sandboxed hosting planned
- Parameter automation ready

## Contribution Guidelines
- Work on feature branches
- Keep modules independent where possible
- Add tests for new DSP
- Do not overwrite existing files without coordination
- Document public interfaces

## Next Steps
- Integrate ASIO/WASAPI audio device layer
- Add vocal processing chain (de-esser, compressor, saturation)
- Guitar/bass amp modeling or specialized processing
- Timeline / arrangement view
- JUCE or custom UI layer
