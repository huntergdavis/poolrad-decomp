# Shared helpers: census and proof

**Generated** by `tools/readable/apply_helpers.py --write-doc` from the last `--apply` run; do not edit by hand.
The helpers are in `include/poolrad/readable/dos_helpers.h`; the rewritten routines are in `src/readable/shared_helpers/`.

## Census over the 217 routines that include `dos16.h`

- 642 local helper functions (not counting `body` and the routine's own functions) with 373 different shapes.
- 278 of them (43%) have one of the 24 shapes with a shared name (every shape that occurs at least three times, except the ones whose text uses a file's own enum names).
- A shape is the text without comments, with the function's name and its parameter names replaced.

## Proof (`same_code.py`, -std=c11 -O2, gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0)

- 161 routines rewritten to use the shared helpers: **159 SAME** (kept), 2 not SAME (dropped, no file), 56 without a shared helper.

| Shared helper | Shape (md5) | Original names | Copies | Routines kept SAME |
|---|---|---|---:|---:|
| `push_al` | 7196c9 | `push_al`, `push_al_value`, `push_byte` | 138 | 136 |
| `push_frame_far_pointer` | f2e8e1 | `push_frame_pointer`, `push_frame_ptr`, `push_ptr` | 20 | 20 |
| `frame_address` | 209a9e | `frame`, `fr`, `slot` | 16 | 16 |
| `push_cs_pointer` | bb8098 | `push_cs_off`, `push_cs_ptr`, `push_code_address`, `push_text` | 10 | 10 |
| `push_local_address` | 16d2a1 | `push_local_ptr`, `push_local`, `push_frame_address`, `push_local_buf` | 9 | 9 |
| `frame_below` | fe4e38 | `frame_off` | 7 | 7 |
| `push_far_pointer` | 610209 | `push_far_pointer`, `push_far` | 6 | 6 |
| `push_frame_address` | 2e5fd5 | `push_frame_address`, `push_local_pair`, `push_frame`, `push_local` | 6 | 5 |
| `push_far_pointer_at` | dafa89 | `push_far_ptr`, `push_far_at` | 6 | 6 |
| `push_local_address_below` | c9a17a | `push_ss_local` | 5 | 5 |
| `push_frame_word` | fab2a7 | `push_frame_word` | 5 | 5 |
| `clear_ah` | 4e6425 | `clear_ah`, `clear_high_byte` | 5 | 5 |
| `push_ax` | b8179b | `push_ax`, `push_word` | 5 | 4 |
| `clear_ah_after_xor` | db5c3b | `clear_ah` | 4 | 4 |
| `frame_byte` | 1932ed | `local8` | 4 | 4 |
| `frame_store8` | e29d6c | `store8` | 4 | 4 |
| `push_frame_address16` | bce95b | `push_local_pointer` | 4 | 4 |
| `push_live_member` | af70ee | `push_global_pointer`, `push_5d92` | 4 | 4 |
| `frame_word` | b8b7da | `slot`, `frame_word` | 4 | 3 |
| `push_target` | c8abb8 | `push_global_pointer`, `push_saved_pointer` | 4 | 4 |
| `load_live_member` | f58ba8 | `load_rec_pointer`, `set_record_from_global_pointer` | 3 | 3 |
| `push_far_pointer_at_ss` | 5358a5 | `push_far` | 3 | 3 |
| `push_ds_pointer_6826` | 0bc51f | `push_global_pair`, `push_global_pointer`, `push_far_global` | 3 | 3 |
| `frame_store16` | bdcdc1 | `put_slot`, `frame_store` | 3 | 2 |

## Not SAME (dropped)

| File | Verdict | First difference |
|---|---|---|
| `overlay_u86_handler_12a5_dos16.c` | ERROR | unit.c:18:13: error: redefinition of ‘push_target’ |
| `resident_0709_0b66_dos16.c` | ERROR | unit.c:10:16: error: redefinition of ‘frame_byte’ |
