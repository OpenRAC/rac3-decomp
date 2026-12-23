#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} MpSoundSlotView;


/* localdecomp:start func_L39_005F3668 */
extern s32 mp_level_sound_count;
extern s32 mp_level_sound_def_count;
extern u8 *mp_level_sound_defs;
extern u8 mp_sound_state[];
extern s32 sound_start(u8 *, s32, s32, s32, s32);

/* Plays one of the extra sounds that follow the level's sounds in the table, chosen by group, b
   and c (four per group). Returns the slot or -1. */
s32 sound_play_variant_mp(u32 group, s32 b, s32 c, s32 flags, s32 moby, s32 volume) {
    s32 index;
    s32 slot;
    u8 *sound;

    if (group == 0xFFFFFFFF) {
        return -1;
    }
    index = group * 4 + b * 2 + c + mp_level_sound_count;
    if (index >= mp_level_sound_def_count) {
        return -1;
    }
    slot = sound_start(mp_level_sound_defs + index * 32, flags, moby, 0, volume);
    if (slot >= 0) {
        sound = mp_sound_state + (slot << 7);
        *(s32 *)(sound + 220) = moby;
        *(s16 *)(sound + 202) = index;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3668 */
