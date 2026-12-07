# JQ ONE — AUDIO TREE

JQ ONE is an original JUCE-based parametric equalizer project. It is designed as an independent product with its own name, code and visual identity, using a modern spectrum-EQ workflow as inspiration rather than copying proprietary assets or implementation.

## Current foundation

- JUCE 8 / C++17
- VST3 target for Windows and macOS
- Eight functional parametric bell bands
- Per-band frequency, gain, Q and enable parameters
- Host parameter/state serialization
- GitHub Actions build jobs for Windows and macOS

## Build locally

Install CMake and a supported C++ toolchain, then run:

```sh
cmake -S JQ-ONE -B build
cmake --build build --config Release --target JQOne_VST3
```

JUCE is fetched by CMake from its upstream repository. The first configure requires network access.

## Roadmap

- Custom interactive frequency-response graph and spectrum analyzer
- Additional filter shapes (low/high cut, shelves, notch and band-pass)
- Per-band solo/bypass and stereo channel modes
- A/B comparison, undo/redo, input/output metering and preset management
- Natural Phase and Linear Phase modes, subject to proper DSP design and validation
- AAX format in a later phase, requiring the Avid AAX SDK and its licensing/setup requirements

## Important

The current build is an initial functional DSP foundation, not a feature-equivalent replacement for commercial equalizers. Builds must pass CI and be tested in each target DAW before being described as production-ready.
