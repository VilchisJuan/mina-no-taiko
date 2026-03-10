# Reusability Rules

## Principle
Every component, widget, and system must be designed for reuse. Never duplicate logic - if something exists, use it. If it doesn't exist yet, build it reusable from the start.

## UI Components
- All UI elements (buttons, labels, sliders, panels) are generic and configurable.
- Customize via parameters: text, size, color, font, callback, style.
- Example: one Button class used everywhere - menus, settings, song select, pause screen.
- Never hardcode a button (or any widget) for a single screen.

### Existing reusable components
- **Button** (ui/button.h): Configurable label, position, size, ButtonStyle (incl. corner_radius), on_click callback.
  Methods: set_position, set_size, set_label, set_style, set_on_click, set_selected, activate.
- **Carousel** (ui/carousel.h): Tilted ring layout with smooth scroll animation.
  Configured via CarouselConfig (center, button_size, vertical_spacing, horizontal_shift,
  scale_falloff, alpha_falloff, corner_radius, max_visible, scroll_speed, button_style).
  Items added via add_item(label, callback). Selected item is centered; others fan out upper-left/lower-left.
  Renders items back-to-front with per-item scale and alpha.
- **Renderer** (rendering/renderer.h): Batched 2D drawing. draw_quad() supports rounded corners
  via SDF shader (corner_radius + border_width). draw_circle()/draw_circle_outline() for filled/outlined circles.
  draw_textured_quad() for textured rects. Shared across all rendering.
- **TextRenderer** (rendering/text_renderer.h): Embedded bitmap font. draw_text() and measure_width().
  Used by Button, Carousel, and any code that needs text.
- **SceneElement** (scene/scene_element.h): Abstract base for all dynamic scene elements.
  Provides position, size, visibility, and virtual lifecycle/update/render methods.
- **Scene** (scene/scene.h): State subclass managing named SceneElements. add_element/remove_element/
  get_element/clear_elements. Delegates lifecycle, input, update, render to all elements.
  Extend Scene to build specific game screens.
- **Track** (scene/elements/track.h): Horizontal lane element. Configured via TrackConfig
  (position, size, color, corner_radius). Reusable in any scene.
- **Note** (scene/elements/note.h): Filled circle note. Configured via NoteConfig (radius, color,
  NoteType, speed). Moves left each update. Can be deactivated on hit.
- **HitZone** (scene/elements/hit_zone.h): Border-only circle. Configured via HitZoneConfig
  (radius, border_width, color). is_x_inside() checks if a point falls within the zone.

## Game Systems
- Note rendering, scoring, and animation systems are data-driven.
- Note types are configured via data, not separate code paths per type.
- Timing, judgement, and scoring logic is centralized - not duplicated across game modes.

## Rendering
- One sprite batch pipeline handles all 2D drawing (game sprites, UI, text).
- Shared shader programs - don't write a new shader for each visual effect if an existing one can be parameterized.
- Texture atlas system is shared across UI and gameplay.

## Audio
- One SFX playback interface for all sound effects (hit sounds, UI sounds, feedback).
- Music player is reusable for menus, gameplay, and previews.

## How to Apply
1. Before writing a new class or function, check if something similar already exists.
2. If it exists, extend or parameterize it rather than duplicating.
3. If it doesn't exist, design it with configuration in mind (pass data, not assumptions).
4. Keep components self-contained: no hidden dependencies on specific screens or states.

## What NOT to Do
- Copy-paste a button with different hardcoded text/colors for each screen.
- Write separate render functions for the same kind of sprite in different contexts.
- Create parallel scoring logic for different game modes.
- Embed screen-specific behavior inside a generic component.
