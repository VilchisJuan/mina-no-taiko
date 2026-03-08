# Build & Dependencies

## Build System
- CMake 3.22+ with vcpkg manifest mode (`vcpkg.json`).
- Toolchain file: `vcpkg/scripts/buildsystems/vcpkg.cmake`.

## Commands
```bash
# Configure
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake

# Build
cmake --build build --config Release

# Run
./build/Release/mina-no-taiko
```

## Dependencies (vcpkg ports)
- sdl3, glm, nlohmann-json, freetype, catch2
- Header-only (vendored in `third_party/`): miniaudio, glad, stb_image

## Testing
- Framework: Catch2.
- Unit tests in `tests/` directory, mirroring `src/` structure.
- Audio latency benchmarks as separate test targets.
- Input timing accuracy tests with simulated timestamps.
- Run tests: `ctest --test-dir build --output-on-failure`
