# ABYSSAL — Dark Ambient FX (VST3)

A JUCE-based stereo effects processor for heavy, distorted dark ambient, horror, drone and experimental sound design.

## Included processing

- **Drive:** input gain into asymmetric soft clipping for dense harmonics.
- **Crush:** quantisation/degradation control.
- **High-pass / Low-pass:** resonant-free tone shaping for controlling rumble and harshness.
- **Delay / Feedback:** dark feedback echoes.
- **Space:** algorithmic reverb amount and room size.
- **Drift:** very slow modulation for subtle instability.
- **Tape Freeze:** stops feeding new input into the delay buffer, allowing the existing feedback tail to continue.
- **Mix:** dry/wet blend for the distortion/filter/delay stage.

The project saves and restores parameter state and exposes automatable parameters to the DAW.

## Build on Windows (Visual Studio 2022)

Requirements:
- Windows 10/11
- Visual Studio 2022 with **Desktop development with C++**
- CMake 3.22 or newer
- Internet connection on first configure (CMake downloads JUCE 8.0.6)

1. Extract this folder.
2. Open **x64 Native Tools Command Prompt for VS 2022**.
3. Change directory to this folder.
4. Run:

```bat
cmake -S . -B build -A x64
cmake --build build --config Release
```

The VST3 is normally copied by JUCE to:

```text
C:\Program Files\Common Files\VST3\ABYSSAL.vst3
```

If the copy step is blocked by Windows permissions, find `ABYSSAL.vst3` under `build\ABYSSAL_artefacts\Release\VST3\` and copy it manually to the VST3 folder above.

## Load in REAPER

1. Open REAPER.
2. Go to **Options → Preferences → Plug-ins → VST**.
3. Confirm `C:\Program Files\Common Files\VST3` is in the VST plug-in paths.
4. Click **Re-scan** (or clear cache and re-scan).
5. Add **ABYSSAL** to an audio track as an effect.

## Suggested starting point: ruined cathedral drone

- Drive: 17 dB
- Mix: 70%
- Crush: 0.10
- High-pass: 28 Hz
- Low-pass: 4.8 kHz
- Delay: 560 ms
- Feedback: 0.62
- Space: 0.85
- Drift: 0.30

For bass-heavy sources, keep the high-pass low but raise it if subsonic energy builds up. Reduce feedback if echoes accumulate or become unstable. Use the track output level to compensate for added loudness.

## Signal flow

Input → Drive / soft clip → Crush → High-pass → Low-pass → Feedback delay → Dry/wet mix → Reverb → Output

## Important notes

- This package contains the complete editable C++ project, not a precompiled `.vst3` binary. The binary must be built on Windows using the steps above.
- The Freeze control is a feedback-delay hold, not a spectral/granular freeze.
- This is a first working version (v1.0 foundation). Always test at low monitor volume first; aggressive feedback and distortion can produce unexpectedly loud signals.


## Build automatically in the cloud (no Visual Studio/CMake installation on your PC)

This project includes `.github/workflows/windows-vst3.yml`, which builds the VST3 on a GitHub-hosted Windows runner.

1. Create a GitHub account if you do not already have one.
2. Create a new repository named `ABYSSAL`.
3. Upload the contents of this project ZIP to that repository (including the hidden `.github` folder).
4. Open the repository's **Actions** tab and select **Build ABYSSAL VST3 (Windows x64)**.
5. Click **Run workflow**.
6. When the run finishes successfully, open it and download the artifact named `ABYSSAL-Windows-x64-VST3`.
7. Extract the downloaded artifact. Copy `ABYSSAL.vst3` to `C:\Program Files\Common Files\VST3`, then rescan VSTs in REAPER.

GitHub builds the plugin remotely; you do not install the compiler toolchain locally. A GitHub account and uploading the project are still required. This workflow does not mean a compiled binary is already included in this ZIP.
