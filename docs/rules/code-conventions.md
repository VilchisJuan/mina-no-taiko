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

## General
- Keep includes minimal; forward-declare where possible.
- One class per header/source pair (unless tightly coupled small types).
- No global mutable state; pass dependencies explicitly.
