# water-level-watch

Tank-level monitoring with distance-to-fill conversion, pump hysteresis, timestamp ordering and stale-reading rejection. This is a software decision engine, not hardware control; do not connect pumps without independent safety interlocks.

## Tests

```bash
python -m unittest discover -s tests -v
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

## Arduino / ESP32 C++ implementation

The Python implementation and existing C++ ultrasonic LED indicator are retained. A new `SampleWatchdog.h` adds a fail-closed freshness gate: startup without a sample is unhealthy; invalid or stale samples latch a fault; only a valid fresh sample recovers it. The timeout must be nonzero and below 2^31 milliseconds.

The watchdog uses unsigned elapsed-time arithmetic for 32-bit `millis()` rollover and half-range ordering to reject backward/out-of-order clock observations. Check the clock often enough that no unobserved interval reaches 2^31 milliseconds.

Host tests cover startup, exact timeout boundary, stale fault, invalid sample, recovery, rollover and backward-clock rejection. Uno trigger/echo/LED: D2/D3/D8. Classic ESP32: GPIO26/27/18. Level-shift HC-SR04 5V ECHO to 3.3V. This watchdog only grants software permission; it is not an independent pump cutoff. Use overflow, dry-run and electrical protections. Hardware is untested.
