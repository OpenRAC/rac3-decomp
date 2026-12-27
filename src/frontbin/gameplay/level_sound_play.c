#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/level_sound_play.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/system_types.h"
#include "structs/pad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 level_sound_play(s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 39DB38.c's earlier functions (tools/port_from_us.py) */
#define SWAP_LR(x) \
    if ((x) & 0x8000) { (x) = ((x) & ~0x8000) | 0x2000; } \
    else if ((x) & 0x2000) { (x) = ((x) & ~0x2000) | 0x8000; }
void pad_device_update(struct Pad *);
extern u8 sound_slots_base[];
extern s32 sound_start();

/* localdecomp:start func_003A5348 */
extern s32 sound_def_table;
extern s32 level_sound_count;
/* Plays entry sound_index of the level's sound table on moby (which may be 0). Returns the slot
   index, or -1. */
s32 level_sound_play(s32 sound_index, s32 flags, s32 moby) {
    s32 slot_index;
    struct LevelSoundPlaySlotData *slot_base;
    if (sound_def_table == 0) return -1;
    if (sound_index >= level_sound_count) return -1;
    slot_index = sound_start(sound_def_table + sound_index * 32, flags, moby, 0, 0x400);
    if (slot_index >= 0) {
        slot_base = sound_slots_base + slot_index * 128;
        slot_base->moby = moby;
        slot_base->sound_index = sound_index;
    }
    return slot_index;
}
/* localdecomp:end func_003A5348 */

LINKER_REMNANT("asm/remnants", func_003A53D8);
