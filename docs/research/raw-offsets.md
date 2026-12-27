# Raw offsets that are left

A raw offset says how many bytes to go into a record, where the name of a field would say what is there. Almost all of them
are field names now. The counts below are PAL and NTSC-U together.

| Form | Left | Why |
|---|---:|---|
| `*(s32 *)(p + 0x24)` | 75 | Most are a place just before a global, which the code reaches from that global, like `*(vu0_q *)(contact - 0x10)`. The rest is a stream of bytes, or a record with an odd address. |
| `FLD(p, 0x24)` macros | 41 | The field form gives other instructions. A `KEPT` comment is above each macro. |
| `(u8 *)p + 0x10`, given to a function | 1,322 | See below. |
| `((s32 *)p)[4]` | 1,079 | See below. |
| `p->i[0x84 / 4]`, a union of arrays | 197 | Small vectors and tables, where the number is the place in an array. |

The third and fourth form have three reasons:

- **Unknown object.** The pointer is a `void *`, a number or a buffer, and nothing shows what it points to. Most are of this
  kind. Buffers, packets for the GS and data read from the disc belong here too.
- **No field.** The record is known, but the offset is past its known end or in the middle of a field.
- **Bytes.** The field is known, but the compiler makes other instructions for it. GCC 2.95 orders a field access and a raw
  access differently. About 80 were tried and are of this kind.

To remove one, find what the object is, add the field to its struct in `include/structs/` or `include/pvars/`, and
compare the bytes. If the bytes change, keep the raw form.

## By folder

| Folder | `(u8 *)p + 0x10` | `((s32 *)p)[4]` | Unions |
|---|---:|---:|---:|
| `src/levels/shared` | 383 | 386 | 22 |
| `src/us/levels/shared` | 216 | 252 | 18 |
| `src/levels/39_multiplayer_menu` | 121 | 22 | 97 |
| `src/boot_elf/text` | 109 | 74 | 1 |
| `src/us/levels/39_multiplayer_menu` | 55 | 12 | 30 |
| `src/frontbin/ui` | 43 | 10 | 1 |
| `src/frontbin/moby` | 4 | 34 | 0 |
| `src/levels/07_annihilation_nation` | 8 | 24 | 0 |
| `src/frontbin/system` | 23 | 8 | 0 |
| `src/mp_core/libc` | 18 | 12 | 0 |
| `src/mp_core/dme` | 8 | 18 | 0 |
| `src/boot_elf/core` | 7 | 16 | 0 |
| `src/levels/36_vidcomic_1_special_edition` | 11 | 12 | 0 |
| `src/levels/04_marcadia` | 8 | 14 | 0 |
| `src/us/levels/02_florana` | 17 | 2 | 0 |
| `src/us/levels/07_annihilation_nation` | 5 | 14 | 0 |
| `src/us/levels/20_final_boss` | 1 | 3 | 15 |
| `src/frontbin/collision` | 17 | 1 | 0 |
| `src/us/levels/04_marcadia` | 7 | 11 | 0 |
| `src/levels/01_veldin` | 15 | 2 | 0 |
| `src/levels/09_tyhrranosis` | 13 | 4 | 0 |
| `src/levels/20_final_boss` | 1 | 3 | 13 |
| `src/mp_core/font` | 10 | 7 | 0 |
| `src/us/levels/19_thran_asteroid_belt` | 16 | 1 | 0 |
| `src/levels/19_thran_asteroid_belt` | 15 | 1 | 0 |
| `src/levels/03_starship_phoenix` | 12 | 3 | 0 |
| `src/us/frontbin` | 9 | 6 | 0 |
| `src/us/levels/09_tyhrranosis` | 9 | 4 | 0 |
| `src/levels/02_florana` | 10 | 2 | 0 |
| `src/levels/23_holostar_studios_clank` | 9 | 3 | 0 |
| `src/levels/24_insomniac_museum` | 6 | 6 | 0 |
| `src/frontbin/render` | 10 | 1 | 0 |
| `src/mp_core/level` | 0 | 11 | 0 |
| `src/us/boot_elf` | 7 | 4 | 0 |
| `src/levels/16_kerwan` | 5 | 5 | 0 |
| `src/us/levels/23_holostar_studios_clank` | 7 | 3 | 0 |
| `src/levels/17_crash_site` | 7 | 2 | 0 |
| `src/us/levels/05_daxx` | 2 | 7 | 0 |
| `src/frontbin/movie` | 2 | 6 | 0 |
| `src/levels/05_daxx` | 3 | 5 | 0 |
| `src/us/levels/01_veldin` | 8 | 0 | 0 |
| `src/frontbin/text` | 5 | 2 | 0 |
| `src/levels/10_zeldrin_starport` | 3 | 4 | 0 |
| `src/mp_core/gfx` | 7 | 0 | 0 |
| `src/mp_core/sound` | 4 | 3 | 0 |
| `src/us/levels/24_insomniac_museum` | 5 | 2 | 0 |
| `src/frontbin/save` | 1 | 5 | 0 |
| `src/mp_core/card` | 1 | 5 | 0 |
| `src/mp_core/headset` | 5 | 0 | 0 |
| `src/us/levels/03_starship_phoenix` | 5 | 0 | 0 |
| `src/us/levels/10_zeldrin_starport` | 2 | 3 | 0 |
| `src/levels/48_aquatos_sewers_mp` | 0 | 4 | 0 |
| `src/mp_core/input` | 2 | 2 | 0 |
| `src/levels/14_koros` | 3 | 0 | 0 |
| `src/levels/26_kerwan_ranger_missions` | 1 | 2 | 0 |
| `src/levels/35_vidcomic_5` | 3 | 0 | 0 |
| `src/mp_core/fx` | 1 | 2 | 0 |
| `src/mp_core/kernel` | 2 | 1 | 0 |
| `src/mp_core/rt` | 0 | 3 | 0 |
| `src/mp_core/voice` | 0 | 3 | 0 |
| `src/us/levels/14_koros` | 3 | 0 | 0 |
| `src/us/levels/16_kerwan` | 0 | 3 | 0 |
| `src/us/levels/17_crash_site` | 3 | 0 | 0 |
| `src/us/levels/22_mylon` | 3 | 0 | 0 |
| `src/frontbin/math` | 0 | 2 | 0 |
| `src/frontbin/network` | 2 | 0 | 0 |
| `src/levels/08_aquatos` | 2 | 0 | 0 |
| `src/levels/11_obani_moons` | 2 | 0 | 0 |
| `src/levels/12_rilgar` | 0 | 2 | 0 |
| `src/levels/13_holostar_studios_ratchet` | 0 | 2 | 0 |
| `src/levels/18_aridia` | 0 | 2 | 0 |
| `src/levels/29_tyhrranosis_ranger_missions` | 0 | 2 | 0 |
| `src/levels/30_vidcomic_unnamed` | 0 | 2 | 0 |
| `src/levels/33_vidcomic_2` | 1 | 1 | 0 |
| `src/mp_core/mp` | 2 | 0 | 0 |
| `src/us/levels/12_rilgar` | 0 | 2 | 0 |
| `src/us/levels/13_holostar_studios_ratchet` | 0 | 2 | 0 |
| `src/us/levels/18_aridia` | 0 | 2 | 0 |
| `src/us/levels/26_kerwan_ranger_missions` | 0 | 2 | 0 |
| `src/us/levels/30_vidcomic_unnamed` | 0 | 2 | 0 |
| `src/us/levels/36_vidcomic_1_special_edition` | 2 | 0 | 0 |
| `src/frontbin/effects` | 1 | 0 | 0 |
| `src/frontbin/hero` | 0 | 1 | 0 |
| `src/levels/06_starship_phoenix_under_attack` | 1 | 0 | 0 |
| `src/levels/21_obani_draco` | 1 | 0 | 0 |
| `src/levels/22_mylon` | 1 | 0 | 0 |
| `src/mp_core/medius` | 1 | 0 | 0 |
| `src/mp_core/moby` | 1 | 0 | 0 |
| `src/mp_core/mpeg` | 1 | 0 | 0 |
| `src/mp_core/net` | 1 | 0 | 0 |
| `src/mp_core/storage` | 1 | 0 | 0 |
| `src/mp_core/stream` | 1 | 0 | 0 |
| `src/us/levels/08_aquatos` | 1 | 0 | 0 |
| `src/us/levels/11_obani_moons` | 1 | 0 | 0 |
| `src/us/levels/21_obani_draco` | 1 | 0 | 0 |
| `src/us/levels/34_vidcomic_3` | 1 | 0 | 0 |
| `src/us/mp_core` | 1 | 0 | 0 |

## Files with twenty or more

| File | `(u8 *)p + 0x10` | `((s32 *)p)[4]` | Unions |
|---|---:|---:|---:|
| `src/levels/39_multiplayer_menu/ui/mp_recent_refresh.c` | 2 | 0 | 28 |
| `src/levels/39_multiplayer_menu/ui/mp_profile_editor_setup_skins.c` | 0 | 0 | 29 |
| `src/us/levels/39_multiplayer_menu/ui/mp_profile_editor_layout.c` | 0 | 0 | 24 |
| `src/boot_elf/text/moby/moby_get_joint_matrices.c` | 0 | 22 | 0 |
| `src/frontbin/moby/moby_get_joint_matrices.c` | 0 | 22 | 0 |
