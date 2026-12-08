# Performance

## ESP32-S3 observation (2026-12-08)

On ESP32-S3 at 240 MHz with Arduino ESP32 core 3.3.10, the hardware harness timed CRC-32 over a fixed 32-byte input for 10 batches of 10,000 calls. The observed minimum and maximum were both 1,765 cycles/call. Timing-loop overhead was not separately measured or subtracted, so this is not an isolated function-cost measurement. Other APIs were not timed individually.

Compiler optimization settings, isolated library flash/static RAM and stack use were not measured. No worst-case performance claim is made.
