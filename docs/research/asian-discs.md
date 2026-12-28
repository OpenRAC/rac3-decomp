# The Japanese and Korean discs

Both are retail NTSC discs. They are build targets too: [asian-versions.md](../build/asian-versions.md) says how. This
page says what they hold, as checked on 2026-12-27 before any function was changed for them.

| | Korea | Japan |
|---|---|---|
| Title | *Ratchet & Clank: Gonggu Jeonsa Reloaded* | *Ratchet & Clank 3: Totsugeki! Galactic Rangers* |
| Boot file | `SCKA_200.37`, version 1.00 | `SCPS_150.84`, version 1.03 |
| Date on the disc | 2004-10-20 | 2004-11-03 |
| Size in bytes | 3,563,421,696 | 3,159,588,864 |
| SHA-1 | `00d16773afa81d413b7e08110abe4ec0d0eb1c05` | `a684a0193bc25a2ade92b8efef59b2f5876babf2` |
| Levels | 51, the same as NTSC-U | 51, the same as NTSC-U |

NTSC-U is from 2004-09-23 and PAL from 2004-09-30, so these are the two newest builds. The table of contents, the
programs and their sections have the same layout as on the discs we build. The addresses differ: both discs have a font
of their own in `core.data`, and everything after it moves up.

## How much of the code is the same

Code is compared with all addresses masked, and a piece that many levels share counts once. PAL and NTSC-U have 55% in
common this way, because the times differ between 50 and 60 Hz.

| | Same as NTSC-U | Same as PAL | On either |
|---|---|---|---|
| Japan | 94.4% | 53.8% | 94.8% |
| Korea | 65.0% | 46.8% | 65.3% |

**Japan** is NTSC-U's code with the same compiler options. Of the 24,987 functions of NTSC-U in
[`config/us/map.tsv`](../../config/us/map.tsv), 714 have changed.

**Korea** is close to the same source, but built with `-ffast-math`. A division by a constant is a multiplication there,
and two constant factors in a row are one. This was tested on 3,346 functions of `src/us/`, compiled with and without
the option:

| | Same in Korea | Differs in Korea |
|---|---|---|
| The option does not change the function | 2,379 | 210 |
| The option changes the function | 53 | 704 |

So 210 of them have other source. 146 of those 210 have changed in Japan too.

## What changed

Most changes are in the menus, the save screens, the text, the help messages, the vendor and the online menus. Korea has
an online server of its own, and it leaves out the Sly 2 demo. Japan leaves out the demo and the network setup program.

Some are fixes of the game. These are on both discs:

| Function | What is new |
|---|---|
| `utf8_next_char` | Reads the middle bytes of a character of three or more bytes. This is a bug of PAL and NTSC-U ([original_bugs.md](../game/original_bugs.md)) |
| `holo_glove_update` | Stops when its moby is gone |
| `launched_enemy_die` | Tests two more fields of its moby first (+0xB4 and +0xB6) |
| `fps_cam_place` | A second limit on an angle before it turns the camera |
| `laser_l16_beam_trace` | Handles one more moby class, 0x1A77 |
| `weapons_all_max_level` | Starts at item 39, not at 0 |
| `vidcomic_spawn_weapon` | The weapon has draw distance 0xFF, not 0x20. PAL has this too |

### In both Asian versions

Menus and text:

- Text has two-byte characters. The colour codes in a text can be locked off.
- The confirm button in the menus is circle or cross, depending on the menu. The online menu joins a game with square.
- The disc table's language row is 6 in Japan and 7 in Korea, and the console's language is not read. The screen type
  still is.
- The boot shows the legal text (0x1827) on a screen of its own, before the text about saving.
- A finished save game loaded in the front end shows a message. The save screen waits some frames before it reports a
  missing card.
- The attract mode has 16 pages, not 28. The scale of help texts can change.
- The stats screen never shows a rank below 1.

Skins and codes:

- The pause menu checks two button codes. Up, down, up, down and three times square unlocks skin 0x10. Up, up, down,
  down, left, left, right, right and three times square unlocks skin 0x11. A blinking message then shows the skin's name
  for two times 60 frames.
- A third byte of skin flags is `story_flags[236]`. Local profiles can choose skins 18 and 21.

Play:

- The draw functions of many effects return when their moby is gone (`RETURN_IF_REMOVED`).
- The Rift Inducer's rift ends when its weapon is cleaned up.
- A gun's wall test runs only within 60 units, and on Aquatos the lock-on skips the wall test over 64 units.
- Agents more than 60 units from the gravity point end.
- Veldin has a third help line, and the boss of Daxx saves a checkpoint.
- The museum queues its titles before the menus are drawn.

Multiplayer:

- In Japan the online main menu only has local play and exit, and the network modules are not loaded.
- A multitap in port 2 is not used.
- The radar stays on the right in games with three or more players.

### Only in Korea

- The online menus take circle as well as cross.
- Lines of text are higher: 0x15 for 0x10 in the front end and the message boxes, 0x14 for 0x12 in subtitles.
- Some texts have other numbers, and a message box can have the scale 0, which means the usual one (assumed).
- The multiplayer program can turn the console off and cleans up first.

## What they are good for

- **A third version.** Japan needs few new functions: 119 pieces of code, 2.8% of the distinct code, are on no other
  disc.
- **A check of the C.** The same source with another option must give Korea's bytes too. Where our C matches NTSC-U but
  not Korea, and the function was not changed, the original source was written in another way.
