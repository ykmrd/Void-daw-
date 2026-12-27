# VOID DAW

A professional deathcore-focused digital audio workstation for Windows.

## Status
Foundation branch (`dev/grok-foundation`) contains:
- Modular C++ audio engine
- Mixing console with channel strips
- Metal-oriented DSP (Noise Gate, Distortion)
- Plugin host architecture (VST3-ready interface)
- Unit tests

## Building
```bash
cmake -B build -S .
cmake --build build
ctest --test-dir build
```

## Architecture
See `docs/ARCHITECTURE.md` for module layout and contribution guidelines.

## Development
- Parallel development is supported via modular design.
- Feature branches recommended.
- Coordinate on shared interfaces (Mixer, PluginHost, etc.).
