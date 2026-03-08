# Architecture Rules

## Master Clock
- Audio is the master clock. All game time derives from audio playback position.
- Never use wall-clock time for gameplay timing.
- Store all timing values as `int64_t` microseconds internally.
- Apply user-configurable audio/input offset calibration.

## Game Loop
- Fixed timestep update (1000Hz) with interpolated rendering.
- Update order: poll input -> advance game state -> queue audio events.
- Render: interpolate positions between last two update states, then draw.
- Never block the render thread on audio or I/O.
- Default frame rate target: 144 FPS (VSync off, hybrid sleep + busy-wait limiter).
- Window starts maximized and is resizable.

## Threading Model
- Main thread: input polling, game logic updates, rendering.
- Audio thread: high-priority, managed by miniaudio. Never allocate, lock, or do I/O here.
- Asset loading: can use async I/O but must complete before gameplay starts.

## State Machine
- Top-level states: Loading, Menu, SongSelect, Gameplay, Results.
- Each state owns its update() and render() methods.
- State transitions are explicit, never implicit.
