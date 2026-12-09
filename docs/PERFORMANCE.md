# Performance

## ESP32-S3 measurements (2026-12-09)

Measured on ESP32-S3 revision v0.2 at 240 MHz with ESP-IDF 5.5.1, Xtensa GCC 14.2.0 and `-O3`. The dedicated profile firmware is in `tests/hardware_esp32s3/`. It verified `CERTIVOX_ALL14_PASS|passed=14/14` before tracing. Each API received 64 representative calls; the Hamming(7,4) encoder recorded 128 calls because the decoder also invokes it. Timings are observed per-call mean, minimum and maximum from instrumented function intervals. The entry/exit hook work for the measured function is outside its own interval; nested calls and their instrumentation affect the caller interval. No matched loop baseline is subtracted. These values are observations, not worst-case execution-time guarantees.

| API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `certivox_crc8_compute` | 64 | 1673 | 1673 | 1675 |
| `certivox_crc16_compute` | 64 | 1450 | 1450 | 1452 |
| `certivox_crc24_compute` | 64 | 1355 | 1355 | 1355 |
| `certivox_crc32_compute` | 64 | 1415 | 1415 | 1418 |
| `certivox_crc64_compute` | 64 | 2043 | 2043 | 2044 |
| `certivox_crc_update_byte_u32` | 64 | 62 | 62 | 62 |
| `certivox_crc_combine_u32` | 64 | 94479 | 94428 | 95860 |
| `certivox_crc_reflect_poly_u32` | 64 | 297 | 297 | 297 |
| `certivox_hamming74_encode` | 128 | 57 | 57 | 57 |
| `certivox_hamming74_decode` | 64 | 63 | 63 | 63 |
| `certivox_hamming84_encode` | 64 | 237 | 237 | 239 |
| `certivox_hamming84_decode` | 64 | 85 | 85 | 85 |
| `certivox_secded_parity_u32` | 64 | 331 | 326 | 336 |
| `certivox_secded_check_u32` | 64 | 544 | 536 | 552 |

CRC buffer timings use a fixed 32-byte deterministic pattern. Scalar functions use fixed representative values or a short deterministic input sequence. The exact call inputs are visible in `tests/hardware_esp32s3/main/main.c`.

## Flash, static RAM and stack

An uninstrumented `-O3` ESP-IDF map attributes **2,383 bytes of linked flash sections** and **0 bytes of static RAM sections** to all 14 production source objects. This sums the per-file contributions in that validation image; it is not an installed archive size or a guarantee for other link configurations. The complete uninstrumented firmware image was 208,256 bytes, including ESP-IDF runtime and the validation harness. Stack usage was not measured.

The profile build can be configured with `-DCERTIVOX_HW_TRACE=ON`; use `OFF` for the uninstrumented footprint map. No production algorithms were changed for these measurements.
