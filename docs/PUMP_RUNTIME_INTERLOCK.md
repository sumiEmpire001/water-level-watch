# Pump runtime interlock

A C++11 fixed-state runtime guard for a pump request. It enforces a maximum
continuous run duration, rejects invalid sensor/tank state, and latches a
lockout until a cooldown and independent safe confirmation are supplied.
Unsigned elapsed-time arithmetic supports 32-bit Arduino `millis()` rollover.

This is not a pump driver, dry-run sensor, overflow detector, contactor,
fuse, or electrical safety system. The caller must ensure outputs default OFF
on reset and use independent physical tank-low/high protections, motor
overload protection, suitable isolation, and a hardware emergency stop.
Do not connect a pump directly to a microcontroller GPIO.

Host test: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic cpp/pump_runtime_interlock_test.cpp -o test && ./test`.
