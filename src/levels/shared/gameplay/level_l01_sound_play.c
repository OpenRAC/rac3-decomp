#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004AADE8 */
extern s32 level_sound_base_index;
extern s32 sound_definition_count;
extern u8 *sound_definition_table;
extern u8 sound_slots_base[];
extern s32 sound_start(u8 *, s32, s32, s32, s32);

/* Plays sound `sound_index` of the level's sound table, counted from the level's base index, on
   `owner` at full volume. `a3` is kept in the slot at +0x54. Returns the slot, or -1. */
s32 level_l01_sound_play(s32 sound_index, s32 flags, s32 owner, s32 a3)
{
    s32 slot;
    u8 *slot_base;

    if (sound_definition_table == 0) {
        return -1;
    }
    sound_index = sound_index + level_sound_base_index;
    if (sound_index >= sound_definition_count) {
        return -1;
    }
    slot = sound_start(sound_definition_table + sound_index * 32, flags, owner, 0, 1024);
    if (slot >= 0) {
        slot_base = sound_slots_base + slot * 128;
        *(s32 *)(slot_base + 220) = owner;
        *(s16 *)(slot_base + 202) = sound_index;
        *(s32 *)(slot_base + 276) = a3;
    }
    return slot;
}
/* localdecomp:end func_L01_004AADE8 */

/* localdecomp:start func_L01_004AAE90 */
extern s32 sound_definition_count;
extern u8 *sound_definition_table;
extern u8 sound_slots_base[];
extern s32 sound_start(u8 *, s32, s32, s32, s32);

/* Plays level sound `sound_index` (absolute index) at the point at `source` + 0x40, with no
   owner, at `volume`. Returns the slot, or -1. */
s32 func_L01_004AAE90(s32 sound_index, s32 flags, s32 source, s32 volume)
{
    s32 slot;
    u8 *slot_base;

    if (sound_index >= sound_definition_count || sound_index == 0xFFFFFFFF) {
        return -1;
    }
    slot = sound_start(sound_definition_table + sound_index * 32, flags, 0, source + 64, volume);
    if (slot >= 0) {
        slot_base = sound_slots_base + slot * 128;
        *(s32 *)(slot_base + 256) = source;
        *(s16 *)(slot_base + 202) = sound_index;
    }
    return slot;
}
/* localdecomp:end func_L01_004AAE90 */

/* localdecomp:start func_L01_004AAF20 */
extern s32 level_sound_base_index;
extern s32 sound_definition_count;
extern u8 *sound_definition_table;
extern u8 sound_slots_base[];
extern s32 sound_start(u8 *, s32, s32, s32, s32);

/* Plays the level sound at base + `surface` * 4 + `kind` * 2 + `variant` on `owner` at `volume`,
   where `surface` is probably the ground surface (the hero's step sounds use it). Returns the
   slot, or -1. */
s32 surface_sound_play(u32 surface, s32 kind, s32 variant, s32 flags, s32 owner, s32 volume) {
    s32 sound_index;
    s32 slot;
    u8 *slot_base;

    if (surface == 0xFFFFFFFF) {
        return -1;
    }
    sound_index = surface * 4 + kind * 2 + variant + level_sound_base_index;
    if (sound_index >= sound_definition_count) {
        return -1;
    }
    slot = sound_start(sound_definition_table + sound_index * 32, flags, owner, 0, volume);
    if (slot >= 0) {
        slot_base = sound_slots_base + (slot << 7);
        *(s32 *)(slot_base + 220) = owner;
        *(s16 *)(slot_base + 202) = sound_index;
    }
    return slot;
}
/* localdecomp:end func_L01_004AAF20 */

/* localdecomp:start func_L01_004AAFD0 */
typedef int q_004AAFD0 __attribute__((mode(TI)));
extern u8 sound_slots_base[];

/* Gives sound slot `slot` a fixed offset in its owner's local space (sets flag 0x40 and stores
   the vector). Always returns 1. */
s32 sound_slot_set_local_offset(u32 slot, q_004AAFD0 *offset) {
    if (slot < 52) {
        u8 *slot_base = sound_slots_base + slot * 128;
        *(s32 *)(slot_base + 0x118) |= 0x40;
        *(q_004AAFD0 *)(sound_slots_base + slot * 128 + 0xF0) = *offset;
    }
    return 1;
}
/* localdecomp:end func_L01_004AAFD0 */

LINKER_REMNANT("asm/levels", func_L01_004AB010);
