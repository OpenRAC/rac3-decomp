#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00574948 */
typedef int u128_00574948 __attribute__((mode(TI)));

typedef struct UnderwaterLoopVarsMp {
    s32 sound_index;
    s32 slot;
} UnderwaterLoopVarsMp;

typedef struct UnderwaterSoundSlotViewMp {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0x2F];
    void *p100;
} UnderwaterSoundSlotViewMp;

extern u8 view_camera_mp[];
extern s32 camera_underwater_mp[];
extern u8 mp_sound_slot_positions[];
extern u8 mp_sound_state[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);

/* Keeps a looping sound at the listener while the first camera's flag at +0x450 is set, and
   stops it when the flag clears. */
void sound_underwater_loop_update_mp(u8 *emitter) {
    UnderwaterLoopVarsMp *pvars = *(UnderwaterLoopVarsMp **)(emitter + 8);
    UnderwaterSoundSlotViewMp *sound_slot;
    s32 playing;

    if (pvars->slot != -1) {
        *(u128_00574948 *)(mp_sound_slot_positions + (pvars->slot << 7)) = *(u128_00574948 *)view_camera_mp;
    }
    sound_slot = (UnderwaterSoundSlotViewMp *)(mp_sound_state + (pvars->slot << 7));
    playing = 0;
    if (sound_slot->p100 == emitter) {
        playing = sound_slot->bD0 != 0;
    }
    if (camera_underwater_mp[0] != 0) {
        if (playing == 0) {
            pvars->slot = sound_play_at_object_mp(pvars->sound_index, 0x15, emitter, 0x400);
        }
    } else if (playing != 0) {
        sound_stop_mp(pvars->slot);
        pvars->slot = -1;
    }
}
/* localdecomp:end func_L39_00574948 */
