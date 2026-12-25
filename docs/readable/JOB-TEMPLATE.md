# Job: make routine {ROUTINE} readable

You work on ONE C routine. Original: {LINES} lines (repository file `{SOURCE}`). Your folder: `{FOLDER}`.
You change only how it reads. The program must stay exactly the same: a tool checks that and its answer is final.

## Files (read in this order, nothing else is needed)

1. `original.c` - the routine. Never edit it.
2. `../../kit/STYLE.md` - what you may and may not change, with one finished example.
3. `NAMES_FOR_THIS_JOB.md` - names that may fit this routine. A name that is only an address means nobody knows its meaning: keep it.
4. `CONTEXT.md` - what merged documents say about this routine (may be empty).
5. Only if you need them: `../../kit/include/poolrad/recovered/names.h` (constants, prefix `PR_`) and `../../kit/include/poolrad/readable/dos_helpers.h` (shared helpers).

## Where to write

ONLY `work/new.c` (it starts as a copy of `original.c`). Write no other file. Do not touch the repository.

## Steps

1. Run `./check.sh`. It must print `... SAME ...` for the untouched copy. If it does not, stop and print its output.
2. **Names and constants.** In `work/new.c` replace numbers by names from `names.h` and local `enum`s (frame offsets), rename local variables and the routine's function, using only names you can justify. Run `./check.sh`.
3. **Comments.** At the top: routine id, one sentence on what it does for the game, taken only from `CONTEXT.md` or the original comments. Explain odd instructions. Do not guess game meanings. Run `./check.sh`.
4. **Structure (optional).** One change at a time, `./check.sh` after each. Shared helpers from `dos_helpers.h`: if the original has its own small helper function, delete it and call the lower-case shared one of the same body (`push_al`, `push_target`, `push_cs_pointer`, ...; see `STYLE.md`); if the original writes the group inline, use the UPPER CASE macro (`PUSH_FAR_POINTER_AT`, `PUSH_NIL_POINTER`, `ENTER_FRAME`, `LEAVE_FRAME`). Nested `if` to early `return`. A DIFFERENT here is normal.
5. Stop when the code reads well or you have no more safe ideas.

## When the answer is DIFFERENT or ERROR

- `./check.sh` prints the first difference. Undo the LAST group of changes you made: `cp best.c work/new.c` puts back the last SAME version; then redo your changes in smaller groups, leaving out the one that caused it.
- Three DIFFERENT or ERROR in a row end the job: the script restores the last SAME version and writes GAVE_UP. Then do nothing more.
- Never edit `original.c`, `best.c`, `RESULT.txt` or `.state.json`. Never change the tool.

## Never do

Change the order of `rd8/rd16/wr8/wr16/push16/pop16` or of calls; change a number's value, width or sign; remove or add a call; remove a `cmp8`/`or8`/`xor16`/`sub16` even if its result is unused; invent a meaning for an address; write game text that is not already in `original.c` or `CONTEXT.md`.

## Your final answer

Print the one line in `RESULT.txt` and nothing else. Example: `{FOLDER} SAME checks=4 best=changed lines=37 sha=1a2b3c4d5e6f`.
`SAME best=changed` is a success. `SAME best=unchanged` means you improved nothing. `GAVE_UP` keeps the last SAME version (maybe the original).
