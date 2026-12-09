# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCERTIVOX_BUILD_TESTS=ON -DCERTIVOX_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 14/14 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.

## ESP32-S3 validation (2026-12-08)

The Arduino ESP32 core 3.3.10 harness ran on ESP32-S3 at 240 MHz and reported `CERTIVOX_HW|PASS`. The validation includes 10,000 seeded CRC differential cases, known-answer vectors, Hamming/SECDED checks and exhaustive small-codeword cases. The CRC update-byte operation is checked against an independent bitwise CRC-32 oracle. This run validates the harness's enumerated checks; it is not an exhaustive 32-bit SECDED data-domain test.

The harness includes the current `src/certivox_*.c` implementations directly. Its former source paths were stale and prevented compilation; those test-only include paths were corrected. The timed CRC-32 workload processes a fixed 32-byte buffer for 10 batches of 10,000 calls. The observed batch extrema were both 1,765 cycles/call at 240 MHz. The sketch does not subtract a matched timing-loop baseline, so this is a harness measurement rather than an isolated function-cost claim. Compiler optimization flags, per-API timing, flash/RAM attribution and stack usage were not measured in this run.

## ESP32-S3 API profile (2026-12-09)

The dedicated ESP-IDF project under `tests/hardware_esp32s3/` built with ESP-IDF 5.5.1, Xtensa GCC 14.2.0 and `-O3`, then ran on ESP32-S3 revision v0.2 at 240 MHz. It printed `CERTIVOX_ALL14_PASS|passed=14/14`; its independent fixed-value checks include standard CRC vectors, a one-byte CRC update reference, CRC-32 concatenation and clean Hamming/SECDED cases. The full seeded and exhaustive small-codeword tests remain in the host suite and prior Arduino hardware run. The profile timed all 14 APIs, with 64 calls per API except the Hamming(7,4) encoder, which was entered 128 times because its decoder calls it. See `PERFORMANCE.md` for exact timing and per-file map results. The hardware profile is not an exhaustive 32-bit SECDED-domain test.
