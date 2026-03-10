# Mina no Taiko

Taiko no Tatsujin-style rhythm game in C++20. Low latency is the top priority.

## Performance Optimization (mandatory)
Always find the best optimization for the game in every implementation. Every code path
must be written to run as smoothly as possible:
- Minimize allocations in hot paths (update, render, input). Prefer pre-allocated buffers.
- Batch draw calls; never issue one draw call per object when batching is possible.
- Avoid unnecessary copies; pass large types by const reference, move when transferring ownership.
- Prefer contiguous data structures (vector) over node-based ones (list, map) for cache locality.
- Mark hot-path code with `// HOT PATH` comments so future authors know to keep it fast.
- Profile before micro-optimizing: prefer algorithmic improvements over instruction-level tricks.
- Keep the render loop free of string formatting, file I/O, or allocation outside debug overlays.
- Use the FPS counter (F3) to verify that changes do not regress frame rate.

Read ONLY the rule file relevant to the current task:

- docs/rules/tech-stack.md - Libraries, dependencies, versions
- docs/rules/architecture.md - Game loop, timing, sync, threading
- docs/rules/audio.md - Audio engine, mixing, latency, audio thread
- docs/rules/input.md - Input polling, calibration, hit windows
- docs/rules/rendering.md - OpenGL, sprites, batching, shaders, animations
- docs/rules/code-conventions.md - Naming, style, resource management
- docs/rules/build.md - CMake, vcpkg, build commands, testing
- docs/rules/project-structure.md - Directory layout, module responsibilities
- docs/rules/reusability.md - Reuse components, no duplicated logic
- docs/rules/library-policy.md - When and how to propose library changes

## Self-Updating Rules (mandatory)
Whenever a code change affects any rule file, update that rule file in the same action:
- New module/system added -> update project-structure.md
- Library added, swapped, or removed -> update tech-stack.md and build.md
- New reusable component created -> update reusability.md with its usage
- New convention established -> update code-conventions.md
- Architecture or threading model changed -> update architecture.md
- New rule file created -> add it to this index above
- Rule becomes outdated or wrong -> fix or remove it immediately

Never leave rule files out of sync with the actual codebase.
