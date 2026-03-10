# Code Conventions

## Naming
- `snake_case` for functions, variables, file names.
- `PascalCase` for types (classes, structs, enums).
- `UPPER_SNAKE_CASE` for constants and macros.

## Style
- Prefer `constexpr` over `#define`.
- Headers use `#pragma once`.
- Mark hot-path functions with `// HOT PATH` comment.
- No exceptions in hot paths; use error codes or `std::expected`.

## Resource Management
- RAII for all resources (no raw `new`/`delete`).
- `std::unique_ptr` for ownership, raw pointers for non-owning references.
- OpenGL handles wrapped in RAII types with custom deleters.
- miniaudio resources cleaned up in destructors.

## Performance Optimization
- Always find the best optimization in every implementation. Every code path must run as smoothly as possible.
- Minimize allocations in hot paths (update, render, input). Prefer pre-allocated buffers.
- Batch draw calls; never issue one draw call per object when batching is possible.
- Avoid unnecessary copies; pass large types by `const&`, move when transferring ownership.
- Prefer contiguous data structures (`std::vector`) over node-based ones (`std::list`, `std::map`) for cache locality.
- Mark hot-path code with `// HOT PATH` comments so future authors know to keep it fast.
- Profile before micro-optimizing: prefer algorithmic improvements over instruction-level tricks.
- Keep the render loop free of string formatting, file I/O, or allocation outside debug overlays (FPS counter).
- Use the FPS counter (F3) to verify that changes do not regress frame rate.

## Debug Overlays
- FPS counter: toggled with F3 key. Rendered by GameLoop after state render, before end_frame().
- Debug overlays may allocate/format strings since they are not active during normal gameplay.

## General
- Keep includes minimal; forward-declare where possible.
- One class per header/source pair (unless tightly coupled small types).
- No global mutable state; pass dependencies explicitly.
