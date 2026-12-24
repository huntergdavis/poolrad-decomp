# Enhanced art and sound: where it plugs in, and how sets work

Written 2026-12-24 as part of the platform proposal ([PLATFORM_API.md](PLATFORM_API.md),
[`include/poolrad/platform.h`](../../include/poolrad/platform.h)). It answers the owner's
binding input of the same day:

> "it wont' stay EGA. I want to backport the graphics (at least character portraits) from the
> amiga, as well as backport the audio tracks from all different versions."

It builds on [ROADMAP.md](../../ROADMAP.md) stages 6 (optional Amiga art) and 7 (optional C64
audio). Nothing is implemented. No game art, music or sound is in the repository or will be:
sets are made on the owner's machine from media the owner supplies.

Marks as in [PLATFORM_NEEDS.md](PLATFORM_NEEDS.md): **C** seen in recovered C, **N** only in the
notes, **A** assumed, **W** checked on the web (link and date given).

## 1. Rules

1. **Presentation only.** An art or sound set changes what is shown and heard. It never writes
   the DOS image, never draws a random number, never changes timing the game can observe, and
   is not recorded in a save. The same replay with and without a set must give byte-identical
   guest RAM and saves; that comparison is a required test.
2. **The original stays the reference.** The core always keeps the EGA planes exactly as the
   original would (they feed the comparison tests); enhanced art is composed into the
   presented frame next to them, never instead of them in the planes.
3. **Fallback per item.** A set may cover one portrait or every image. Anything a set lacks
   falls back to the next set in `pr_core_config.art_sets`/`sound_sets` and finally to the
   original, so an incomplete set always works.
4. **Replace at the call, never by recognising pixels.** The substitution point is where the
   game still knows "load block N of archive X" and "draw that bitmap at x, y" (section 3).
5. **The core knows no platform.** It names a cue; the backend plays a file it is given.

## 2. Video: what the interface must allow

The draft first fixed 16 colours at 320x200. That is gone. Three models were compared:

| Model | What it is | Nintendo DS (checked against libnds and GBATEK, W) | Web | Verdict |
| --- | --- | --- | --- | --- |
| **(a) one indexed frame, up to 256 palette entries** | The core composes everything into one 8-bit picture. EGA art uses entries 0..15; each enhanced image placed on screen gets its own range (an Amiga portrait of up to 32 colours takes, say, 16..47). | Matches the hardware: an 8-bit bitmap background (`BgType_Bmp8`) indexes the 256-entry standard palette of 15-bit colours, so palette ranges cost nothing and the picture goes in unconverted. A 4-bit-per-channel Amiga colour fits 5 bits exactly (A: that the Amiga version uses 12-bit OCS colour is not checked here). | One texture upload per frame after a palette lookup (64,000 pixels at 1x), or a palette shader. | **Default.** |
| (b) several layers, each with its own palette | The backend composes base picture, portraits and overlays. | Still one shared palette for bitmap backgrounds: libnds says extended palettes (16 x 256 per background) apply only to tiled backgrounds with 16-bit map entries; "everything else will continue to use standard palette memory" (`include/nds/arm9/background.h`, BlocksDS libnds `0a32e33`, 2026-12-23). So layers would not give separate palettes for bitmaps, and every backend would need a compositor. | Easy, but duplicated in every backend. | Rejected for the interface; the core composes. |
| (c) truecolour frame | `PR_PIXELS_XRGB8888`, no palette. | A 16-bit direct-colour bitmap (`BgType_Bmp16`, 15-bit colour plus a transparency bit) takes twice the VRAM of (a) and a per-pixel 32-to-15-bit conversion on the CPU. Possible at 1x; not the default. | Trivial. | **Optional** capability (`PR_CAN_XRGB8888`), for sets whose images need more than 256 colours on screen together. |

**Size.** The frame is 320x200 times `pr_core_config.scale` (1 to 4, at most 1280x800), fixed for
one run. At scale 2 the original art is drawn doubled and a set can supply portraits with twice
the detail in the same screen area, so the game's layout does not move. A portrait that is
*larger on screen* than the original's area would need a new layout, which is a later, separate
decision. On a DS the backend keeps scale 1 (320x200 already exceeds the 256x192 screen; a 2x
indexed frame is 256,000 bytes against 656 KiB of VRAM in total, GBATEK). On the web any scale
works.

**What it costs in the core.** At 1x the composed frame is 64,000 bytes (indexed) or 256,000
bytes (truecolour) on top of the EGA planes; `pr_core_memory_size(config)` reports it, together
with a budget for decoded set images.

## 3. Where enhanced art plugs in

The game loads every picture it draws through one resident routine, **`RES_0464:0111`**: it takes
an archive name (a Pascal string such as a family name), a **block ID byte**, two flags and a
destination bitmap slot, appends the extension constant, opens the archive and decodes the block
into a heap bitmap (**C** `pr_r0464_load_0111_cpu` in [`overlay_u40c_symbols_003b_cpu.c`](../../src/recovered/overlay_u40c_symbols_003b_cpu.c);
**N** [RES_0464_LOAD_0111_CPU.md](../re/RES_0464_LOAD_0111_CPU.md), 19 relocation-backed call sites).
The drawers then take that bitmap and a position. So the plan is:

1. at `0464:0111`, record in a core-side table: *bitmap object → (archive name, block ID, item)*;
2. at the drawers, look the bitmap up; if the chosen art set has that item, compose the
   replacement into the presented frame at the same place (in its own palette range), while the
   original EGA write still happens in the planes;
3. when a later EGA write lands inside a replaced area (a menu over a portrait), drop the
   replacement for that area, so the screen never shows stale enhanced art.

Known loaders and drawers, with what identifies the asset:

| Routine | Role | What it knows | Source | Mark |
| --- | --- | --- | --- | --- |
| `RES_0464:0111` | load block N of archive X into a bitmap slot | archive name, block ID, slot | above | C |
| U3B9 entry 6 `+05D9` | two-slot **portrait** cache: loads block IDs with slot-specific unit strings through `0111` | block IDs, which slot | [`overlay_u3b9_entry6_05d9_cpu.c`](../../src/recovered/overlay_u3b9_entry6_05d9_cpu.c), [OVL_03B9_05D9_CPU.md](../re/OVL_03B9_05D9_CPU.md) | C |
| U3B9 `+04F9` | portrait handler: reads the character object at `DS:5D92`, its bytes `+0BBh` and `+0BCh`, a table at `DS:286F`, builds a name and calls `+05D9` | the two portrait numbers of a character (A: head and body, from the 88x40 `HEAD` and 88x48 `BODY` families) | [`overlay_u3b9_handler_04f9.c`](../../src/recovered/overlay_u3b9_handler_04f9.c), [U3B9_HANDLER_04F9.md](../re/U3B9_HANDLER_04F9.md) | C |
| U6F entry 3 `+0482` with leaf `+032F` | **character combat icon** builder: record bytes `0xBD`, `0xBE` (IDs), `0xC0` (letter index into `DS:08C5`), `0xC1..0xC6` (six colour bytes) recolour and merge a picture pair | IDs, frame letter, per-character colours | [`overlay_u6f_0482_picture_build.c`](../../src/recovered/overlay_u6f_0482_picture_build.c), [`overlay_u6f_032f_picture_merge.c`](../../src/recovered/overlay_u6f_032f_picture_merge.c), [U6F_0482_PICTURE_BUILD.md](../re/U6F_0482_PICTURE_BUILD.md) | C |
| U3CE entry 4 `+01C8` | **monster/icon pair** loader into `DS:5E5A + 8*slot`: frames `p3` and `p3+80h`, `p3+40h` for names ending in `T`, palette call `0464:1E5C` on one branch | name, ID, frame, slot | [`overlay_u3ce_entry4_01c8.c`](../../src/recovered/overlay_u3ce_entry4_01c8.c), [U3CE_ENTRY4_01C8.md](../re/U3CE_ENTRY4_01C8.md) | C |
| U3CE `+0022` | `Load24x24Set`: combat tiles into `DS:5E52` from a start index | block, start index | [`overlay_u3ce_handler_0022_dos16.c`](../../src/recovered/overlay_u3ce_handler_0022_dos16.c) | C |
| U40C `+003B` | 8x8 symbol sets (`8X8D`) | set block | [`overlay_u40c_symbols_003b_cpu.c`](../../src/recovered/overlay_u40c_symbols_003b_cpu.c), [OVL_040C_003B_CPU.md](../re/OVL_040C_003B_CPU.md) | C |
| U1C `+0856` | ECL opcode `0Eh` **PICTURE**: the script's picture ID; loads it through U3B9 entry 2 into `DS:6ABE` and draws it with U3B9 entry 1 at cell (3,3), or calls U25 entry 7 | picture ID, window | [`overlay_u1c_picture_0856.c`](../../src/recovered/overlay_u1c_picture_0856.c), [U1C_PICTURE_0856.md](../re/U1C_PICTURE_0856.md) | C (bounded) |
| U1C `+2AA2` | ECL opcode `31h` SPRITE OFF | — | [`overlay_u1c_sprite_off_2aa2.c`](../../src/recovered/overlay_u1c_sprite_off_2aa2.c) | C (provisional) |
| U17 `+0627` | start-up pictures (two `0111` loads; `TITLE` is 320x200) | IDs | [NATIVE_COLD_START_U17_PICTURE_ROUTE.md](../re/NATIVE_COLD_START_U17_PICTURE_ROUTE.md), [COLD_START_TITLE_ASSET_PROVENANCE.md](../re/COLD_START_TITLE_ASSET_PROVENANCE.md) | N |
| U75 `+02A4` (five loads), U36 `+002D` (two) | unknown roles | — | RES_0464_LOAD_0111_CPU.md | unknown |
| `RES_0464:0D71` | clipped **sprite compositor**, 16 far callers, dirty-row tables | bitmap, x, y, flags | [`resident_0464_sprite_0d71_cpu.c`](../../src/recovered/resident_0464_sprite_0d71_cpu.c), [RES_0464_SPRITE_0D71_CPU.md](../re/RES_0464_SPRITE_0D71_CPU.md) | C |
| `RES_0464:1951` | plane-by-plane **blit** | bitmap, row, column | [`resident_0464_blit_1951_cpu.c`](../../src/recovered/resident_0464_blit_1951_cpu.c) | C |
| U3B9 entry 7 `+0708` | range-checked record-slot sprite draw through `0D71` | slot, x, y | [`overlay_u3b9_entry7_0708_cpu.c`](../../src/recovered/overlay_u3b9_entry7_0708_cpu.c) | C |

Art families whose block layout is verified (88x40 `HEAD`, 88x48 `BODY`, 24x24 `CHEAD`, `CBODY`,
`CPIC`, `COMSPR`, 8x8 `8X8D`, 320x200 `TITLE`, and `BACPAC`, `DUNGCOM`, `ICON`, `RANDCOM`,
`SQRPACI`, `WILDCOM`): [docs/formats/EGA.md](../formats/EGA.md). `PIC` and `FINAL` do not fit that
layout and are unsupported so far.

**Unknown:** which archive name each call site passes (the names are game constants, kept out of
the repository as hashes); the format of `PIC`; what `0464:1E5C` does to the palette; the roles of
U75 `+02A4` and U36 `+002D`; the path that draws the 3D view walls (`WALLDEF`, `8X8D` tiles);
animation and the meaning of the `T` suffix; and how Amiga image IDs and frames map to DOS IDs,
which is the core of ROADMAP stage 6.

## 4. Sound: the original as events, music as named cues

**Original sound** stays what the DOS game makes: speaker and Tandy PSG tone changes
(`pr_plat.tones`), plus optional samples if the undecoded timer handler turns out to play them.

**Music and enhanced effects** are cues. The core says "`battle_start`"; the sound set's manifest
lists one or more files that answer that cue, each with a format; the core passes the first one
whose format the backend declared (`pr_plat.music_formats`) to `pr_plat.music`. A cue no set
answers is silent (or keeps the original tones for effects). The backend never learns what a cue
means.

**Which versions had music** (checked 2026-12-24):

| Version | Music | Source | Mark |
| --- | --- | --- | --- |
| DOS v1.3 (ours) | none established; speaker and Tandy PSG effects. A forum claim that v1.0 played a title tune on Tandy was **not** verified | PLATFORM_NEEDS.md §6 | N / unverified |
| C64 (1988) | one song, at the title screen, 1:37, by David Warhol ("Theme from Pool of Radiance") | [VGMPF C64 page](https://www.vgmpf.com/Wiki/index.php?title=Pool_of_Radiance_(C64)), [song page](https://www.vgmpf.com/Wiki/index.php?title=Theme_from_Pool_of_Radiance) (the latter: "may have also been used in the Apple II version") | W |
| Amiga (1990) | six tracks by Wally Beben: Intro Camping, Battle Start, Unknown 1-3, Ending; written in Soundtracker and converted to his own player | [Zophar's Domain track list](https://www.zophar.net/music/amiga/pool-of-radiance), [VGMPF Wally Beben](https://www.vgmpf.com/Wiki/index.php?title=Wally_Beben) | W |
| PC-9801 (1989) | 15 tracks (title, New Phlan, shop, three dungeon themes, wilderness, areas, combat, ending), composed by Seiji Toda, arranged by Masayuki Kurinaga, YM2203 | [VGMPF PC98 page](https://www.vgmpf.com/Wiki/index.php?title=Pool_of_Radiance_(PC98)) | W |
| NES (1991) | 28 tracks by Seiji Toda (title, intro, New Phlan, city hall, inn, shop, tavern, temple, training, three dungeons, wilderness, named areas, encounter, battle begins, combat, boss combat, victory fanfare, victory, game over, ending) | [VGMPF NES page](https://www.vgmpf.com/Wiki/index.php?title=Pool_of_Radiance_(NES)) | W |
| Apple II, Macintosh | no music documented | VGMPF has no page; not checked further | unknown |

The NES and PC-98 lists give a natural cue vocabulary: `title`, `intro`, `town`, `city_hall`,
`inn`, `shop`, `tavern`, `temple`, `training`, `dungeon_1..3`, `wilderness`, per-area themes,
`encounter`, `battle_start`, `combat`, `boss_combat`, `victory`, `camp`, `game_over`, `ending`.
**Where the DOS game decides each moment is mostly unknown.** Known: start-up pictures (U17
`+0627`) and area transitions (the U6F `+22D5` transition prompt, [U6F_22D5_TRANSITION_PROMPT.md](../re/U6F_22D5_TRANSITION_PROMPT.md));
combat start and end, camping, shops and the ending have no identified routine yet. Each cue
gets a hook at a routine call (never a screen recognition), added as those routines are
recovered.

**How a set's music is played** (DS figures are estimates unless marked):

| Way | Fits | Size | DS CPU | Web / desktop | Licence examples |
| --- | --- | --- | --- | --- | --- |
| Streamed recording | anything, including FM and SID renderings | IMA-ADPCM about 4 bits per sample: at 22 kHz mono about 0.66 MB per minute; the NES's 28 tracks could be tens of MB on the SD card | the DS channels decode IMA-ADPCM in hardware (W: GBATEK "16x PCM8/PCM16/IMA-ADPCM", libnds `SOUND_FORMAT_ADPCM`); the cost is file reading | Ogg/Opus, decoded by the browser or a small decoder | recordings are the owner's |
| Tracker module | Amiga music after conversion; MOD/XM/S3M/IT | tens to hundreds of KB each, samples in RAM | low: maxmod plays MOD/XM/IT/S3M (W: BlocksDS documentation) on the sound hardware | libxmp (MIT) | maxmod ISC |
| Chip emulation | SID (C64), 2A03 (NES), YM2203 (PC-98), Beben's own Amiga player | a few KB per tune | 2A03 plausible; SID, FM and a 68000 player very likely too heavy beside the game on a 67 MHz ARM9 (unmeasured) | fine | libsidplayfp GPL-2.0, game-music-emu LGPL-2.1, ymfm BSD-3-Clause (W: GitHub, 2026-12-24) |

So a sound set can carry several alternatives per cue (a SID file for desktop and web, an
ADPCM recording of it for the DS), and each platform plays what it can. Beben's music is in his
own player format, not a standard module (W: his quote on VGMPF), so for module playback it has
to be converted first, or recorded.

## 5. Sets

A set is a directory in `PR_AREA_ASSETS`, made by an extractor the owner runs on his own media:

```
amiga/manifest.txt      # one line per item, plain text
amiga/HEAD.012.img      # decoded image: size, palette, indexed pixels (format to be defined)
nes/manifest.txt
nes/title.nsf, nes/title.adpcm.wav
```

A manifest line names an item and its files, for example
`art HEAD 12 0 file=HEAD.012.img` or `cue battle_start module=battle.xm wav=battle.adpcm.wav`.
Items are keyed by the DOS archive family, block ID and item, so the lookup in section 3 is one
table search; cues are keyed by name. The original set is implicit and always last. Image files
use a trivial indexed format so the core can decode them without allocation or a PNG library;
the extractor does the hard conversion.

Comparison tests always run with the original set. The rule in section 1 is tested by running the
same replay with each set and comparing guest RAM and save bytes.

## 6. Source media

| Media | State | For |
| --- | --- | --- |
| DOS v1.3 | present (owner's `resources/DOS/POOLRAD/`) | the game and the reference set |
| Amiga | "local ZIP archives" (ROADMAP stage 6); contents, image format and palette depth **not decoded in this tree** | portraits, icons, Beben's music |
| C64 | **missing**: `resources/C64/` empty (ROADMAP stage 7) | Warhol's title theme |
| NES | **missing** | 28 tracks |
| PC-9801 | **missing** | 15 FM tracks, some different portraits (VGMPF) |
| DOS v1.0 | **missing**; only needed if the claimed Tandy title tune is wanted and real | |
| Apple II, Macintosh | missing; no music documented | |

Extractors read only what the owner supplies, write sets on the owner's machine, and are tested
on synthetic data. No extracted image, track or text is committed.
