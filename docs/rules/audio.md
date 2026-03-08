# Audio Rules

## Library
- miniaudio (single-header). WASAPI exclusive mode on Windows.
- Target < 10ms end-to-end audio latency.

## Audio Thread (HOT PATH)
- Runs on a dedicated high-priority thread (managed by miniaudio callback).
- NEVER allocate memory, lock mutexes, or do file I/O on this thread.
- Use lock-free ring buffers for communication with the main thread.
- Direct PCM mixing; no intermediate buffers where avoidable.

## Sound Effects
- Pre-decode ALL sound effects to PCM in memory at load time.
- Hit sounds must play with zero decode overhead.
- Use a fixed pool of voices for SFX mixing.

## Music Playback
- Stream music with a read-ahead buffer (decoded on a loader thread, not the audio thread).
- Track playback position in microseconds for sync.
- Expose current audio position atomically for the game loop to read.

## Sync
- The audio position is the single source of truth for gameplay timing.
- Note judgement compares input timestamp against expected note time (both audio-clock-relative).
- Support audio/visual offset calibration stored in user config.
