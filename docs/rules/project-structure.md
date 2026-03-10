# Project Structure

```
mina-no-taiko/
  CMakeLists.txt          # Root build config
  vcpkg.json              # Dependency manifest (sdl3, glad, glm)
  README.md               # Developer setup instructions
  CLAUDE.md               # Rules index (always loaded, kept slim)
  docs/rules/             # Detailed rules (loaded on demand)
  src/
    main.cpp              # Entry point: init GameLoop, register states, run
    core/                 # Game loop, timing, state machine
      game_loop.h/cpp     # Owns SDL window, GL context, fixed-timestep loop
      timer.h/cpp         # High-res timer via SDL_GetPerformanceCounter
      state_machine.h/cpp # State interface + StateMachine (register, transition)
    input/                # Input polling
      input_manager.h/cpp # Per-frame key/mouse state from SDL events
    rendering/            # OpenGL renderer
      shader.h/cpp        # Shader compile/link wrapper
      renderer.h/cpp      # Batched 2D quad renderer (colored + textured + circles)
      text_renderer.h/cpp # Embedded 8x8 bitmap font atlas, text drawing
    ui/                   # Reusable UI components and states
      button.h/cpp        # Generic button: label, style, position, callback
      carousel.h/cpp      # Vertical carousel: wrapping navigation, configurable
      menu_state.h/cpp    # Main menu state using Carousel, transitions to Gameplay
    scene/                # Scene/element system for dynamic scene composition
      scene_element.h     # Abstract base for all scene elements
      scene.h/cpp         # State subclass managing a collection of SceneElements
      elements/           # Reusable scene element implementations
        track.h/cpp       # Horizontal lane element (configurable via TrackConfig)
        note.h/cpp        # Filled circle note (configurable color, speed, NoteType)
        hit_zone.h/cpp    # Border-only circle for hit registration zone
    game/                 # Gameplay logic
      gameplay_state.h/cpp # Gameplay scene: track, hit zone, note spawning, hit detection
    audio/                # (planned) Audio engine, sync, mixing
    beatmap/              # (planned) Beatmap parsing and timing data
    utils/                # Shared helpers (only when truly shared)
  assets/
    shaders/              # (planned) .vert and .frag files
    textures/             # Sprite sheets, backgrounds
    sounds/               # SFX (wav/ogg), pre-decoded at load
    beatmaps/             # Song data + timing files
    fonts/                # Font files (when FreeType is added)
  tests/                  # Catch2 tests mirroring src/ layout
```

## Module Responsibilities
- **core/**: Owns the main loop, high-res timer, and state transitions. No game-specific logic.
- **input/**: Owns SDL input polling, tracks per-frame key presses, mouse state.
- **rendering/**: Owns batched quad renderer (quads, circles, outlines), shader management, embedded bitmap font text. All drawing goes through Renderer.
- **ui/**: Reusable UI components (Button, Carousel). States (MenuState) compose these components. Components are configured via parameters, never hardcoded for one screen.
- **scene/**: Scene/element framework. SceneElement is the abstract base; Scene is a State that manages a dynamic collection of elements. Elements (Track, Note, HitZone) are reusable building blocks loaded into any scene.
- **game/**: Gameplay logic. GameplayState extends Scene, spawning notes, detecting hits, tracking score. Consumes input to judge notes against the hit zone.
- **audio/**: (planned) Owns miniaudio lifecycle, audio clock, SFX playback, music streaming.
- **beatmap/**: (planned) Parses beatmap files into timed note data.
