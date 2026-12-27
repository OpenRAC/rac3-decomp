#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/globals_audio.h"


/* localdecomp:start func_L39_00573C58 */
extern u8 view_camera_mp[];
extern struct MpLevelSoundDefs *mp_level_sound_defs;
extern u8 mp_sound_state[];
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp(s32);
extern void sound_stop_mp(s32);

/* Update of a spherical sound emitter: while the listener is within its radius, plays its sound
   again each time a random delay runs out; past the radius plus 1 it stops the sound. */
void sound_emitter_sphere_update_mp(struct SoundEmitterSphereRecord *emitter) {
    struct SoundEmitterSphereVars *pvars = emitter->pvars;
    f32 distance;
    s32 flags;
    struct SoundSlot *sound_slot;
    s32 four = 4;
    if (pvars->unk_14 == 0) return;
    if (pvars->unk_00 < 0) return;
    distance = vec_distance(view_camera_mp, &emitter->unk_40);
    if (distance < emitter->unk_0C) {
        flags = 0;
        if (mp_level_sound_defs[pvars->unk_00].flags) flags |= 4;
        sound_slot = mp_sound_state + (pvars->slot_index << 7);
        if (sound_slot->unk_100 == emitter && sound_slot->state) return;
        if (timer_tick(&pvars->timer)) {
            pvars->slot_index = sound_play_at_object_mp(pvars->unk_00, flags, emitter, 0x400);
            if (pvars->unk_08 > 0) {
                /* Delay in frames: a random number of seconds between sub[1] and sub[2], at 50
                   frames a second. */
                pvars->timer = (s32)((pvars->unk_04 + rand_below_mp(pvars->unk_08 - pvars->unk_04)) * 50.0f);
            }
        }
    } else if (emitter->unk_0C + 1.0f < distance) {
        s32 slot_index = pvars->slot_index;
        if (slot_index != -1) {
            struct SoundSlot *stop_slot = mp_sound_state + (slot_index << 7);
            if (stop_slot->unk_100 == emitter && stop_slot->state) sound_stop_mp(slot_index);
        }
        pvars->slot_index = -1;
    }
}
/* localdecomp:end func_L39_00573C58 */
