# U25 inventory-loss caller at +1DF0

Census row 121, `OVL_0025_1DF0`, is one game-owned far callable.
Sheep Recall 358391 establishes calls through slot 002B:0089 at
U001C:+1E30 for the active character and +1E7D for a party member.
The calls resume at +1E35 and +1E82 respectively.

The original occupies U0025 [1DF0,1EA6), GAME.OVR [092C3,09379),
182 bytes and 62 starts through RETF 6 at +1EA3. SHA-256
`15e39f6c11da1bdd86619b293cb1595c4d754f65e9f85b909d459098d113e03a`.

`src/recovered/overlay_u25_item_loss_1df0_cpu.c` walks the member's
live inventory. An unsigned item word at +37h in 25..255 reduces
the running stack chance by 50. A word above 255 reduces it by 90.
Both reductions saturate at zero. It composes raw U9E dice and
SYSTEM Random for one roll from 1 to 100 per reached item. It
saves the next pointer before the removal decision and calls
relocated :1509 only when the roll is at most the adjusted chance.
A walk beyond the configured item limit stops at +1E14.

Pinned original-byte replay matched CPU, FLAGS, full RAM and
24 ordered synthetic removal frames in 32 cases across all 62
starts, with 65 item visits and 62 original dice and Random
executions. Coverage includes thresholds, saturation and cumulative
chance, a cycle, changed item and saved links, relocated bindings,
A20, stops, transfers and reached-frame limits. A strict consumer
using the public header compiled, linked and ran.

Replay starts at loaded code with flat A20-off RAM and bounded
frames. The removal effect is synthetic. Native C loading,
activation and downstream removal remain unverified. The
already credited dice and removal callees add zero credit.
One bounded callable is eligible on merge. Strict full-C credit is zero.

## Registered real removal comparisons

`tools/overlay/ovl_0025_1df0_cpu_audit.py` retains the 32 directed
parent cases above. They use synthetic removal effects and check the
parent boundary contract. A separate directed case uses the credited
`RES_00BA_1509` checker's linked-inventory and SYSTEM heap layout. It
starts with one allocated item of cost zero, chance 100 and seed zero.
The original executes relocated +1509 and SYSTEM +0254, and the C
callback invokes the corresponding real C composition on the same RAM.
The checker requires one removal and one FreeMem, a changed heap
free-list pointer and an unlinked item. CPU, raw FLAGS and all 1 MiB of
RAM match at +1E91 after the child RETF 8 and at the parent RETF 6 return.
The original head-removal fixture covers 45 parent starts.

The non-head fixture reuses that heap with two allocated, linked
cost-zero items. Seed 1 gives rolls 57 and 30 at chance 50.
The model must keep the first item, pass the second to real +1509,
take the original predecessor-write site +15CD, and free the second
allocation through real SYSTEM +0254. The checker asserts the member
head stays on the first item, the first item's next link becomes null,
and the second item becomes the head of the free list. It compares
CPU, raw FLAGS and full RAM at the child and parent returns.

For this admitted contract every traversed item is a non-null allocated
node in the same live character list. The parent takes the item from
that list, and real dice and Random do not mutate it. Earlier successful
removals unlink only their own node and preserve the saved successor.
Consequently the child's null-target and target-not-found prompts are
outside the contract, respectively requiring a null pointer or a node
absent from the live chain. FreeMem's error branch requires an invalid
free or inconsistent heap, also excluded. The nominal fixture exercises
one legal heap layout. Repeated removals and other valid free-list transitions remain outside
these two directed cases.
No native activation, error-path composition, or strict credit is claimed.

Run the row with
`python3 tools/overlay/check_checker_builds.py --execute OVL_0025_1DF0`.
