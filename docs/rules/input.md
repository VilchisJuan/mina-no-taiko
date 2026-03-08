# Input Rules

## Polling
- Poll input every frame via SDL3. Never batch or defer input events.
- Record input timestamps at poll time using `SDL_GetPerformanceCounter`.
- Use raw input mode when available for lowest latency.

## Calibration
- Support user-configurable input offset (in microseconds).
- Compensate for known input device latency via calibration.
- Provide an in-game calibration screen (tap-to-beat).

## Hit Windows
- All hit windows defined in microseconds, never frames.
- Judgement tiers (example, tunable):
  - Perfect: +/- 25,000 us (25ms)
  - Great:   +/- 75,000 us (75ms)
  - Good:    +/- 108,000 us (108ms)
  - Miss:    outside Good window

## Mapping
- Support keyboard, gamepad, and drum controller input.
- Input actions: Don (center), Ka (rim), mapped to configurable keys/buttons.
- Store input mappings in user config (JSON).
