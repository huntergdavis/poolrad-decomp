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
