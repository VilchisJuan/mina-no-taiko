# Rendering Rules

## API
- OpenGL 3.3 Core Profile, loaded via glad.
- SDL3 creates the GL context.

## Performance
- Sprite batching: minimize draw calls (batch all same-texture quads).
- Use texture atlases for all game sprites.
- Default target: 144 FPS with VSync off. Hybrid sleep + busy-wait frame limiter.
- VSync toggle: allow enabling/disabling at runtime.
- All UI layouts use a reference resolution (1920x1080) with `min(w/1920, h/1080)` scaling.
- Recalculate layout on window resize; positions are relative, not absolute pixel values.

## Animation
- Frame-interpolated animations decoupled from the fixed update rate.
- Shader-based animations where possible (note pulses, background effects).
- Scrolling notes use interpolated positions, not snapped-to-update positions.

## Text
- Current: Embedded 8x8 bitmap font baked into a GL texture atlas at init.
- Planned: FreeType 2 for variable-size font rasterization.
- Bake glyph atlases at load time, not per-frame.
- Render text via the same sprite batch pipeline (Renderer::draw_textured_quad).

## Shaders
- Current: Shader source embedded as string literals in renderer.cpp.
- Planned: Store shaders in `assets/shaders/` as separate .vert / .frag files.
- Compile and link at startup; report errors clearly.
- Keep uniform updates minimal per frame.
- Single shader handles colored quads (1x1 white texture), textured quads (font atlas),
  SDF rounded rectangles, and border-only shapes (outlines/rings).
- Vertex format: position, color, texcoord, local_pos, quad_size, corner_radius, border_width.
- border_width > 0 produces outline-only rendering (ring/border) by discarding interior pixels via SDF.
- draw_circle() and draw_circle_outline() are convenience wrappers over draw_quad() with corner_radius = radius.
