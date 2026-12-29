# Native Packed Span Clear (`video_clear_packed_span`)

Base commit: `2bf5997f3747f3572455dba70b16de51c12ce248`
Changed production file: `game/src/device_video.c` (`video_clear_packed_span`, lines 388–405)

## Defect

At `2bf5997f`, `src/game/display/frames.c:128-129,142` calls
`video_clear_packed_span(bank, row, left_byte, span_bytes)` for mode 0 (CGA,
`LAYOUT_TWO_BYTE_UNITS`, stride `80`) and mode 2 (Tandy,
`LAYOUT_FOUR_SEPARATE_BYTES`, stride `160`).

In `game/src/device_video.c:388-405`, the implementation discarded its fourth
argument (`(void)value;`), treated `offset` as `row` (`row * stride`), and
passed `length` (`left_byte`) as the `memset` byte count starting at byte 0 of
the row:

- When `left_byte == 0`, `memset(..., 0, 0)` cleared **0 bytes**.
- When `left_byte > 0`, `memset(&bank[row * stride], 0, left_byte)` cleared the
  untouched left prefix `[0 .. left_byte - 1]` and left the target span
  `[left_byte .. left_byte + span_bytes - 1]` uncleared.

## Fix & ABI

The public declaration in `src/game/common/runtime.h:254` and callers in
`src/game/display/frames.c` are unchanged. The definition in
`game/src/device_video.c` keeps the exact ABI
`(uint8_t, uint16_t, uint16_t, uint8_t)` returning `void`, renaming parameters
to `(uint8_t bank, uint16_t row, uint16_t left_byte, uint8_t span_bytes)`:

- **Mode 0 (`LAYOUT_TWO_BYTE_UNITS`, stride `80`)**: validates
  `bank < 2 && row < 100 && span_bytes > 0 && left_byte < 80u && span_bytes <= 80u - left_byte`,
  computes `base = (size_t)row * 80u + left_byte`, checks
  `base + span_bytes <= DEV_PLANE_BYTES` (`8000`), and zeros `span_bytes` at
  `&g_dev.cga_banks[bank][base]`.
- **Mode 2 (`LAYOUT_FOUR_SEPARATE_BYTES`, stride `160`)**: validates
  `bank < 4 && row < 50 && span_bytes > 0 && left_byte < 160u && span_bytes <= 160u - left_byte`,
  computes `base = (size_t)row * 160u + left_byte`, checks
  `base + span_bytes <= DEV_PLANE_BYTES` (`8000`), and zeros `span_bytes` at
  `&g_dev.tandy_banks[bank][base]`.
- **Valid widths**: full-width spans are `80` (mode 0) and `160` (mode 2), both
  of which fit in `uint8_t` without truncation. Checking `left_byte < stride`
  before `stride - left_byte` avoids unsigned underflow, and the within-row and
  bank-size guards block cross-row or out-of-bank writes.
- **Dirty flag and no-op bounds**: `g_dev.frame_dirty = true;` remains
  unconditional even when a call is a guarded no-op (invalid bank/row/bounds,
  `span_bytes == 0`, mode 1, or any other layout mode).
- **Mode 1 EGA preservation and packed guard**: `src/game/display/frames.c:115-119`
  continues to route mode 1 (`LAYOUT_FOUR_BYTE_GROUPS`) directly to
  `fill_ega_cell_rect` (`src/game/display/video.c:57`). Inside
  `video_clear_packed_span`, explicit `if (display_layout_mode == LAYOUT_TWO_BYTE_UNITS)`
  / `else if (display_layout_mode == LAYOUT_FOUR_SEPARATE_BYTES)` dispatch
  ensures mode 1 and other modes perform zero packed-bank or EGA-plane writes.

## Independent Verification Receipt

Corrected ABI-clean rerun receipt (`c74b97a2`) compiled the real
`src/game/display/frames.c`, `src/game/display/video.c`,
`game/src/device_tables.c`, and baseline vs candidate `game/src/device_video.c`
(`2eaef3a34bac7764ce98d7edbba688931908de8987d94bb858e7719bc5d73649`) with
`gcc -std=c11 -Wall -Wextra -ffunction-sections -fdata-sections -Wl,--gc-sections`
(GCC 15.2.0) against a synthetic harness pre-filling non-zero bank sentinels:

| Variant | Opt | Build Exit | Warnings | Passed / Total | Run Exit |
|---|---|---:|---:|---:|---:|
| Baseline (`2bf5997f`) | `-O0` | `0` | `0` | `8 / 30` (22 fail) | `1` |
| Candidate (`2eaef3a3`) | `-O0` | `0` | `0` | `30 / 30` (0 fail) | `0` |
| Baseline (`2bf5997f`) | `-O2` | `0` | `0` | `8 / 30` (22 fail) | `1` |
| Candidate (`2eaef3a3`) | `-O2` | `0` | `0` | `30 / 30` (0 fail) | `0` |

## Readable Variants & Non-Backend Fixtures

Both readable DOS16 variants match the `row * stride + left_byte` clearing
semantics in modes 0 and 2 and are covered by recovered-handler fixtures that do
not exercise the native `frames.c` -> `game/src/device_video.c` backend:

- `src/game/display/clear_display_rectangle_03f1.c` (`RES_03F1_0137`):
  `tests/recovered/test_dos16_handlers.c:592`,
  `tests/recovered/dos16_cases/RES_03F1_0137.json`.
- `src/game/display/clear_display_rectangle_0709.c` (`RES_0709_0DD3`):
  `tests/recovered/test_dos16_handlers.c:446`,
  `tests/recovered/dos16_cases/RES_0709_0DD3.json`.

## Limitations

- Retains `uint8_t span_bytes` to match unchanged `src/game/common/runtime.h:254`;
  out-of-range caller widths `>= 256` wrap modulo `256` at the ABI boundary
  (invalid game inputs not exercised; within-row/bank guards still prevent
  out-of-bounds writes).
- Unconditional `g_dev.frame_dirty = true` is preserved on both valid clears
  and guarded/mode-1 no-ops.
- Because `device.h` and `runtime.h` collide on shared enum names in one
  translation unit, the synthetic verification harness mirrored `enum clear_layer`
  identically (C11 6.2.7p1 compatible with `src/game/common/types.h:109-112` and
  `src/game/display/display.h:45`).
- Synthetic unit verification covers `clear_display_rectangle` ->
  `video_clear_packed_span` / `fill_ega_cell_rect` -> `video_fill_ega_span`
  only. No full-binary build, game startup parity, DOS parity, or credit claim
  is made.
