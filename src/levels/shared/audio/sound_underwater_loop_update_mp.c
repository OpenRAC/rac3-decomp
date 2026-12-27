#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_00574948 */

typedef struct UnderwaterLoopVarsMp {
    s32 sound_index;
    s32 slot;
} UnderwaterLoopVarsMp;

typedef struct UnderwaterSoundSlotViewMp {
    u8 pad0[0xD0];
    u8 unk_D0;
    u8 padD1[0x2F];
    void *unk_100;
} UnderwaterSoundSlotViewMp;

extern u8 view_camera_mp[];
extern s32 camera_underwater_mp[];
extern u8 mp_sound_slot_positions[];
extern u8 mp_sound_state[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);

/*
 * Keeps a looping sound at the listener while the first camera's flag is set, and stops it when
 * the flag clears.
 */
void sound_underwater_loop_update_mp(struct SoundEmitterBoxRecord *emitter) {
    UnderwaterLoopVarsMp *pvars = emitter->pvars;
    UnderwaterSoundSlotViewMp *sound_slot;
    s32 playing;

    if (pvars->slot != -1) {
        *(vu0_q *)(mp_sound_slot_positions + (pvars->slot << 7)) = *(vu0_q *)view_camera_mp;
    }
    sound_slot = (UnderwaterSoundSlotViewMp *)(mp_sound_state + (pvars->slot << 7));
    playing = 0;
    if (sound_slot->unk_100 == emitter) {
        playing = sound_slot->unk_D0 != 0;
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
