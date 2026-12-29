# Strict Clang build evidence

The source delta is limited to three strict-Clang warning repairs and this note.

- Parent: `2bf5997f3747f3572455dba70b16de51c12ce248`.
- Tested source hashes: `shop.c` `4ef792ce`, `equipment.c` `0446de7b`, and `effects.c` `5744d848`.
- Apple Clang 16.0.0, C11 with `-Wall -Wextra -Wpedantic -Werror -Iinclude`, at O0 and O2: the latest 8/8 standalone translation-unit rebuild passed.
- Retained fixture comparisons: shop 60/60 per mode, equipment 516/516 per mode, and effects 1056/1056 per mode.

These are compile and bounded fixture results, not a linked executable or exhaustive behavioral validation. Shop special-type/wrap cases remain unexercised; equipment retains its prior fixture/source gaps; effects retains six bounded supports and five holds.
