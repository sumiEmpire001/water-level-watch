# water-level-watch

Tank-level monitoring with distance-to-fill conversion, pump hysteresis, timestamp ordering and stale-reading rejection. This is a software decision engine, not hardware control.

## Requirements and tests

Python 3.10+; standard library only.

```bash
python -m unittest discover -s tests -v
```

## Arduino / ESP32 C++ firmware

The Python implementation is retained. The C++11 logic at `arduino/WaterLevelWatch/src/WaterLevelWatch.h` validates distance, time ordering, tank height and stale readings, and uses low/high water-level hysteresis. Invalid readings request pump OFF.

A fixed-memory `MedianDistanceFilter` now accepts five valid distance samples and returns their median, rejecting non-finite and out-of-range measurements without changing its window. It uses no heap allocation and is suitable for host tests and small Arduino targets. A median filter reduces isolated spikes but does not detect stuck sensors, condensation, obstructions or systematic calibration error. Feed its output to Monitor only when the filter reports a complete window; otherwise keep actuator permission OFF.

UltrasonicIndicator wiring: Uno trigger D2, echo D3, LED D8; classic ESP32 trigger GPIO26, echo GPIO27, LED GPIO18. **Level-shift the HC-SR04's 5V ECHO to 3.3V before connecting to an ESP32.** Calibrate tank height and sensor dead zone for the actual installation.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The sketch controls an LED, not a pump. Never connect a physical pump without independent dry-run, overflow, electrical isolation, motor protection and normally-off hardware. No physical calibration or board testing has been performed.
