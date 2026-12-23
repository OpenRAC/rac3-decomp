#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct SphereEmitterSoundDef {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} SphereEmitterSoundDef;

/* localdecomp:start func_L39_00572F30 */
extern u8 view_camera_mp_us[];
extern SphereEmitterSoundDef *mp_level_sound_defs_us;
extern u8 mp_sound_state_us[];
extern f32 func_003887C8(void *, void *);
extern s32 func_00388398(void *);
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern s32 rand_below_mp_us(s32);
extern void sound_stop_mp(s32);

/* Ambient sound emitter update: when the hero is within the emitter's radius and the timer ticks,
 * starts a sound via `sound_play_at_object_mp` and schedules the next play; beyond radius plus 1, stops it. */
void sound_emitter_sphere_update_mp_us(u8 *self) {
    s32 *sub = *(s32 **)(self + 8);
    f32 distance;
    s32 flags;
    u8 *slot;
    s32 four = 4;
    if (sub[5] == 0) return;
    if (sub[0] < 0) return;
    distance = func_003887C8(view_camera_mp_us, self + 0x40);
    if (distance < *(f32 *)(self + 0xC)) {
        flags = 0;
        if (mp_level_sound_defs_us[sub[0]].f18) flags |= 4;
        slot = mp_sound_state_us + (sub[4] << 7);
        if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) return;
        if (func_00388398(sub + 3)) {
            sub[4] = sound_play_at_object_mp(sub[0], flags, self, 0x400);
            if (sub[2] > 0) {
                sub[3] = (s32)((sub[1] + rand_below_mp_us(sub[2] - sub[1])) * 60.0f);
            }
        }
    } else if (*(f32 *)(self + 0xC) + 1.0f < distance) {
        s32 index = sub[4];
        if (index != -1) {
            u8 *slot2 = mp_sound_state_us + (index << 7);
            if (*(u8 **)(slot2 + 0x100) == self && slot2[0xD0]) sound_stop_mp(index);
        }
        sub[4] = -1;
    }
}
/* localdecomp:end func_L39_00572F30 */
