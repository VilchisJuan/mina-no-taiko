# Tech Stack

## Core
- **Language**: C++20
- **Build System**: CMake 3.22+
- **Package Manager**: vcpkg (manifest mode with vcpkg.json)

## Audio (CRITICAL - lowest latency path)
- **miniaudio** - Single-header audio library
  - WASAPI exclusive mode on Windows
  - Target < 10ms audio latency
  - Direct PCM mixing, no intermediate buffers where avoidable
  - Decode audio ahead of time, never decode on the audio thread

## Windowing & Input
- **SDL3** - Window creation, input handling, game loop
  - SDL_GetPerformanceCounter for high-resolution timing
  - Poll input every frame, never batch or defer
  - Raw input mode when available for lowest input latency

## Rendering
- **OpenGL 3.3 Core Profile** (via SDL3 context)
  - **glad** - OpenGL loader
  - Batch 2D sprite rendering with texture atlases
  - Frame-interpolated animations decoupled from fixed update rate
  - VSync control: allow disabling for lowest display latency

## Math & Utilities
- **glm** - Vector/matrix math
- **stb_image** - Image/texture loading
- **nlohmann/json** - Beatmap and config file parsing

## Text Rendering
- **Current**: Embedded 8x8 bitmap font (no external dependency, bootstrap phase)
- **Planned**: FreeType 2 + custom atlas baker (when gameplay UI needs variable fonts)

## Testing
- **Catch2** - Unit tests and benchmarks (planned, not yet added to vcpkg.json)

## Current vcpkg.json dependencies
- sdl3, glad, glm

## Planned dependencies (add when needed)
- miniaudio (audio phase), freetype (text upgrade), nlohmann-json (beatmaps/config),
  stb_image (texture loading), catch2 (testing)
