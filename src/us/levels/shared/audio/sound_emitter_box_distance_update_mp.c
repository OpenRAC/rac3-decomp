#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"

extern u8 view_camera_mp_us[];
extern u8 mp_sound_slot_positions_us[];
extern u8 mp_sound_state_us[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern void sound_stop_mp(s32);
#include "vu0.h"
#include "structs/audio_types.h"
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* localdecomp:start func_L39_00573DC8 */
#include "vu0.h"

typedef struct BoxEmitterSoundDef {
    u8 pad0[0xC];
    s32 unk_0C;
    u8 pad10[8];
    u8 unk_18;
    u8 pad19[7];
} BoxEmitterSoundDef;

extern s32 mp_level_sound_defs_us;
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern s32 sound_volume_at_distance(void *, s32, f32, f32, f32);
extern s32 sound_set_volume_mp(u32, s32);
extern s32 rand_below_mp_us(s32);


/* Updates a positional sound emitter: transforms the listener into the emitter's local space with
 * vec_rotate_by_matrix, and when inside the range starts or retunes a sound slot (re-rolling its
 * timer with timer_tick), else stops it. */
void sound_emitter_box_distance_update_mp_us(struct SoundEmitterBoxRecord *self) {
    struct SoundEmitterBoxVars *sub = self->pvars;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 v;
    vu0_v4 w;
    f32 lw;
    f32 lv;
    f32 r;
    s32 flags;
    s32 id;
    struct SoundSlot *slot;
    vu0_q qa, qb;
    vu0_v4 *camera = (vu0_v4 *)view_camera_mp_us;

    s.z = s.y = s.x = self->unk_0C;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*camera));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(self->unk_40));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
    d.w = 0;
    vec_rotate_by_matrix_us(&v, &d, &self->unk_50);
    vec_rotate_by_matrix_us(&w, &s, &self->unk_50);
    lw = vec_length_us(&w);
    lv = vec_length_us(&v);
    if (lv < lw) {
        flags = 0x10;
        if (fabs_asm(v.x) <= 1.0f && fabs_asm(v.y) <= 1.0f && fabs_asm(v.z) <= 1.0f) {
            id = ((BoxEmitterSoundDef *)mp_level_sound_defs_us)[sub->unk_00].unk_0C;
        } else {
            if (v.x > 1.0f) {
                v.x = 1.0f;
            } else if (v.x < -1.0f) {
                v.x = -1.0f;
            }
            if (v.y > 1.0f) {
                v.y = 1.0f;
            } else if (v.y < -1.0f) {
                v.y = -1.0f;
            }
            if (v.z > 1.0f) {
                v.z = 1.0f;
            } else if (v.z < -1.0f) {
                v.z = -1.0f;
            }
            r = vec_length_us(&v);
            id = sound_volume_at_distance(&((BoxEmitterSoundDef *)mp_level_sound_defs_us)[sub->unk_00], 0, lv, r, lw);
        }
        if (((BoxEmitterSoundDef *)mp_level_sound_defs_us)[sub->unk_00].unk_18) {
            flags = 0x14;
        }
        slot = mp_sound_state_us + (sub->unk_10 << 7);
        if (slot->unk_100 != self || slot->state == 0) {
            if (timer_tick_us(&sub->timer)) {
                sub->unk_10 = sound_play_at_object_mp(sub->unk_00, flags, self, id);
                if (sub->unk_08 > 0) {
                    sub->timer = (s32)((sub->unk_04 + rand_below_mp_us(sub->unk_08 - sub->unk_04)) * 60.0f);
                }
            } else {
                sub->unk_10 = -1;
            }
        }
        if (sub->unk_10 != -1) {
            sound_set_volume_mp(sub->unk_10, id);
            vec_rotate_by_matrix_us(&d, &v, &self->unk_10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(d));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(d) : "j"(pr));
            }
            ((MpSoundSlotPositionEntry *)mp_sound_slot_positions_us)[sub->unk_10].unk_00 = *(vu0_q *)&d;
        }
    } else {
        s32 index = sub->unk_10;
        if (index != -1) {
            struct SoundSlot *slot2 = mp_sound_state_us + (index << 7);
            if (slot2->unk_100 == self && slot2->state) {
                sound_stop_mp(index);
            }
        }
        sub->unk_10 = -1;
    }
}
/* localdecomp:end func_L39_00573DC8 */
