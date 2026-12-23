#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct SphereEmitterSoundDef {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[7];
} SphereEmitterSoundDef;

/* localdecomp:start func_L39_00573C58 */
extern u8 view_camera_mp[];
extern SphereEmitterSoundDef *mp_level_sound_defs;
extern u8 mp_sound_state[];
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp(s32);
extern void sound_stop_mp(s32);

/* Update of a spherical sound emitter: while the listener is within its radius, plays its sound
   again each time a random delay runs out; past the radius plus 1 it stops the sound. */
void sound_emitter_sphere_update_mp(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    f32 distance;
    s32 flags;
    u8 *sound_slot;
    s32 four = 4;
    if (pvars[5] == 0) return;
    if (pvars[0] < 0) return;
    distance = vec_distance(view_camera_mp, emitter + 0x40);
    if (distance < *(f32 *)(emitter + 0xC)) {
        flags = 0;
        if (mp_level_sound_defs[pvars[0]].flags) flags |= 4;
        sound_slot = mp_sound_state + (pvars[4] << 7);
        if (*(u8 **)(sound_slot + 0x100) == emitter && sound_slot[0xD0]) return;
        if (timer_tick(pvars + 3)) {
            pvars[4] = sound_play_at_object_mp(pvars[0], flags, emitter, 0x400);
            if (pvars[2] > 0) {
                /* Delay in frames: a random number of seconds between sub[1] and sub[2], at 50
                   frames a second. */
                pvars[3] = (s32)((pvars[1] + rand_below_mp(pvars[2] - pvars[1])) * 50.0f);
            }
        }
    } else if (*(f32 *)(emitter + 0xC) + 1.0f < distance) {
        s32 slot_index = pvars[4];
        if (slot_index != -1) {
            u8 *stop_slot = mp_sound_state + (slot_index << 7);
            if (*(u8 **)(stop_slot + 0x100) == emitter && stop_slot[0xD0]) sound_stop_mp(slot_index);
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L39_00573C58 */
