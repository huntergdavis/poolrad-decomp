# Platform area source evidence

This change adds seven source files and two declaration headers under
[`src/game/platform/`](../../src/game/platform/). It does not activate them,
replace the existing build inputs, or grant credit. The aperture census marks
all seven models flat and not aperture-observable; the caller/callee pairs
are unchanged.

## File and ID groups

| Source | Existing receipt | Count | Roster IDs |
| --- | --- | ---: | --- |
| `channels.c` | Live | 6 | `RES_08AE_1477`, `RES_08AE_14EC`, `RES_08AE_157A`, `RES_08AE_160B`, `RES_08AE_1742`, `RES_08AE_17AE` |
| `files.c` | Frozen read | 8 | `RES_0802_025D`, `RES_0802_02EB`, `RES_0802_050F`, `RES_0802_05CD`, `RES_0802_06E7`, `RES_0802_0716`, `RES_0802_094A`, `RES_0802_095D` |
| `input.c` | Live | 8 | `RES_0899_0059`, `RES_0899_0104`, `RES_0899_0122`, `OVL_0017_0000`, `RES_0709_0C3F`, `RES_0709_0DBE`, `RES_08AE_0000`, `RES_08AE_006C` |
| `runtime.c` | Live | 6 | `RES_0000_00F6`, `OVL_0016_0042`, `OVL_0016_00AC`, `RES_0802_0000`, `RES_0802_0020`, `RES_0899_0000` |
| `sound.c` | Frozen read | 7 | `RES_08AE_00DC`, `RES_08AE_017B`, `RES_08AE_01A5`, `RES_08AE_137C`, `RES_08AE_13B1`, `RES_08AE_13EA`, `RES_08AE_181A` |
| `startup.c` | Frozen read | 5 | `RES_042B_00A4`, `RES_0802_0212`, `OVL_0036_002D`, `OVL_0017_0627`, `OVL_0019_00FD` |
| `video.c` | Frozen read | 6 | `RES_0464_00CF`, `RES_0464_00FF`, `RES_0709_0071`, `RES_0709_0CAB`, `RES_0802_0040`, `RES_0802_0105` |

The receipt manifests, per-mode source pins, and per-ID results were checked
against the added files. The frozen read packet (SHA-256 manifest
`049376e062462b13dd3ac3beea16b6aec6cc5e781647aef6a411730d5b361bc5`)
covers 26 IDs and 799 cases per mode. The live receipt (SHA-256 manifest
`5629449b8c82afd89e7d4a08cd9f14c047ff52047dbb380db43e0f4d03d606b3`)
contributes 20 IDs and 3,613 cases per mode. The 46 distinct IDs matched in
4,412 cases per mode at both O0 and O2. Per-ID result function names match
both providers' identically pinned roster. The roster also pins the parameter
values used to generate the calls. The two explicit variants are
`load_sound_streams(use_psg=false)` and
`load_sound_streams(use_psg=true)`. No new differential run was made.

## Limits and open review items

The results cover scripted callbacks and bounded fixtures. Input cases
include minute and timeout wrap controls. Packed-block output relied on
caller capacity; malformed, zero-length and overflow cases were not tested.
Startup, sound and video fixtures did not establish real hardware, asset
loading, playback, or persistent file behavior. These results do not imply
production parity or review acceptance. In particular, the 24 timer-handler
cases per mode matched state and scripted calls, but initialized the watchdog
at 0 or 3 for a single call. They did not reach expiry or exercise the banner
lookup and exit path.

Four file reviews remain on HOLD. Channels retains the pinned gate behavior
that conflicts with the recorded original quirk, and two channel records are
not fully understood. Files has no output-capacity parameter and retains
unchecked read behavior. Runtime has unresolved heap-save and startup-switch
semantics. Startup retains neutral field names and three unsure roster IDs.
Seven IDs in the combined roster remain unsure.

## Economy header dependency

`platform.h` and `outside.h` provide declarations only and match both evidence
receipts. The Economy change already on main supplies
`TEXT_DRIVER_WATCHDOG_BANNER` in `src/game/common/texts.h`; Platform does not
modify the shared header. Strict C11 syntax checks passed for all seven
translation units at O0 and O2 against the landed header. All 31 enumerators
used by Platform match the pinned provider header, including the watchdog
ordinal (716); other enumerators and the total count differ. This checks
source compatibility only. The archive uses a bench text provider; the
production text loader, link, and watchdog banner output were not verified.
