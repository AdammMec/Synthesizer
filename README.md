# Synthesizer

A simple audio synthesizer implemented in C++23, developed as part of the 4DEV4D course.
The project demonstrates subtractive synthesis using oscillators, envelopes, filters, and audio effects, with a minimal GUI built using Dear ImGui and real-time audio managed via PortAudio.

# Features :

- C++23
- PortAudio (real-time audio I/O)
- Dear ImGui (graphical interface)
- SDL3 (windowing and input handling)
- CMake (build system)
- Thread-safe architecture separating audio engine and GUI
- Cross-platform support (Windows, Linux, macOS)

# Images :

![acceuil](./screenshots//synth.png)

# Launch :


## Build the project :

Make sure you have a C++23 compiler and the required libraries (PortAudio, Dear ImGui, SDL3).

## Commands :

Example with g++ :
g++ main.cpp -o synth -lportaudio -lSDL3
./synth

## Play :

Playable via on-screen buttons or mapped keyboard keys (q, z, s, e, d, f, t, g, y, h, u, j, k on AZERTY layout)
