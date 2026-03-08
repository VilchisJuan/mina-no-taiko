# Mina no Taiko

A Taiko no Tatsujin-style rhythm game built in C++20 with OpenGL.

## Prerequisites

- **C++20 compiler** (MSVC 2022, GCC 12+, or Clang 15+)
- **CMake 3.22+**
- **vcpkg** - C++ package manager

### Installing vcpkg

```bash
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh    # Linux/macOS
./bootstrap-vcpkg.bat   # Windows
```

Set the `VCPKG_ROOT` environment variable to the vcpkg directory, or pass the toolchain file manually (see below).

## Dependencies

Managed automatically by vcpkg (see `vcpkg.json`):

| Library | Purpose |
|---------|---------|
| SDL3    | Windowing, input, game loop |
| glad    | OpenGL 3.3 Core loader |
| glm     | Vector/matrix math |

## First-Time Setup

Run this once to configure the project and download dependencies:

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

This will automatically install SDL3, glad, and glm via vcpkg on the first run.

If vcpkg is installed somewhere else, replace `C:/vcpkg` with your vcpkg path,
or use the `VCPKG_ROOT` environment variable:

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

## Build & Run

After any code change, you need to **build** before running:

```bash
# Build (run this after every code change)
cmake --build build --config Debug

# Run
./build/Debug/mina-no-taiko.exe     # Windows
./build/mina-no-taiko               # Linux/macOS
```

**Quick build + run (one-liner):**

```bash
cmake --build build --config Debug && build\Debug\mina-no-taiko.exe
```

You do **not** need to re-run the configure step (`cmake -B build ...`) unless
you change `CMakeLists.txt` or `vcpkg.json`. Only the build command is needed
after editing source files.

## Controls

| Key        | Action                     |
|------------|----------------------------|
| Up / Down  | Navigate menu              |
| Enter      | Select / activate          |
| Escape     | Quit                       |
| Mouse      | Hover and click buttons    |

## Project Structure

```
src/
  main.cpp              Entry point
  core/                 Game loop, timer, state machine
  rendering/            OpenGL renderer, shaders, text
  input/                Input polling and management
  ui/                   Reusable UI components (Button, Carousel, MenuState)
```

See `docs/rules/` for detailed architecture and coding guidelines.
