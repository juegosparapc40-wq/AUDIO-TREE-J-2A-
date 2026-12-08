# JQ ONE — AUDIO TREE

JQ ONE is an original JUCE 8 / C++17 parametric equalizer project.

## Implemented source features
- Eight independently enabled EQ bands.
- Seven filter shapes: Bell, Low Cut (high-pass), High Cut (low-pass), Low Shelf, High Shelf, Notch and Band Pass.
- Per-band frequency, gain, Q and shape parameters exposed to the host for automation.
- Mono/stereo I/O, global bypass and output trim.
- FFT-based live spectrum data.
- Custom dark interface with draggable EQ nodes and rotary controls.
- Host state save/restore through AudioProcessorValueTreeState.
- VST3 target for Windows and macOS.

## Build
CMake fetches JUCE 8.0.6 from its official repository.

```sh
cmake -S JQ-ONE -B build
cmake --build build --config Release --target JQOne_VST3
```

GitHub Actions is configured in the repository-root `.github/workflows/jq-one-build.yml`. Successful builds upload VST3 artifacts for Windows and macOS.

## Not yet implemented / not yet verified
This is an advanced development build, not yet a commercial-grade, feature-equivalent replacement for FabFilter Pro-Q 4. The displayed combined response is a visual approximation; it is not a calibrated transfer-function plot. DSP coefficient changes currently occur at audio-block boundaries and need smoothing/crossfades and listening validation.

Still planned: solo per band, dedicated Left/Right and Mid/Side modes, true A/B snapshots, undo/redo, preset browser, input/output meters, Natural Phase and Linear Phase processing, and AAX support. AAX requires the Avid AAX SDK and separate developer setup. Pro Tools does not load VST3 natively.

The project uses its own code and identity; no FabFilter code, artwork or proprietary assets are included.
