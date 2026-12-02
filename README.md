# water-level-watch

A water-tank monitoring decision engine with distance-to-fill conversion, low/high pump hysteresis, timestamp validation and fail-closed invalid-reading behavior. The original Python implementation remains unchanged and continues to use caller-provided integer seconds.

## Embedded C++ behavior

The C++11 monitor accepts raw 32-bit monotonic millisecond ticks (normally `millis()`). It uses unsigned subtraction for age checks and modular sequence comparison for sample ordering, so normal operation remains correct across the Arduino `millis()` rollover. Timeouts must be non-zero and below half the 32-bit range; future/ambiguous timestamps, stale readings, duplicate or out-of-order samples, non-finite distances and invalid calibration fail closed and request the pump indicator OFF.

`Settings` accepts:
- tank height in centimetres;
- low and high percentage thresholds (low must be below high);
- maximum reading age in milliseconds (default 300000 ms);
- optional sensor distance offset in centimetres (default 0). The corrected distance is raw distance plus this offset; calibrate it against a measured reference before use.

The C++ time unit intentionally differs from the Python model: milliseconds are used so Arduino `millis()` can be handled safely. The Python code and tests are not modified.

## Tests

Python 3.10+:

```sh
python -m unittest discover -s tests -v
```

C++ host tests:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Arduino / ESP32 demo

Install `arduino/WaterLevelWatch` as an Arduino library and open `WaterLevelWatch > UltrasonicIndicator`.

- Uno: HC-SR04 TRIG D2, ECHO D3, indicator LED D8.
- Classic ESP32: TRIG GPIO26, ECHO GPIO27, indicator LED GPIO18.
- Measure the tank height and calibrate `SENSOR_DISTANCE_OFFSET_CM`.
- **Level-shift the HC-SR04 5V ECHO output to 3.3V before connecting to ESP32.**
- Use a current-limiting resistor for the LED.

The sketch drives an LED only. It does not drive a pump. Never connect a real pump without an independent overflow cut-off, dry-run protection, rated relay/contactor, fuse, electrical isolation and a hardware fail-safe. Host tests and Arduino compilation do not establish calibration or physical safety.
