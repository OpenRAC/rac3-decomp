#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/sound.h"
#include "structs/audio_types.h"

/* localdecomp:start func_L39_005735E0 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    s32 min_delay;
    s32 max_delay;
    s32 delay_timer;
    s32 slot;
} RandomBoxSoundVars;

extern u8 view_camera_mp_us[];
extern u8 mp_sound_state_us[];
extern s32 sound_play_at_object_mp(s32, s32, void *, s32);
extern f32 vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} SoundEmitterBoxUpdateMp2MpSoundState;


/* Checks whether a point lies inside a box-shaped trigger moby (after rotating into its frame) and,
 * when it does and the timer_tick delay has run out, starts a sound slot at a random point inside
 * the box. */
void sound_emitter_random_box_update_mp_us(struct SoundEmitterRandomRecord *self) {
    SoundEmitterBoxUpdateMpView a;
    SoundEmitterBoxUpdateMpView b;
    SoundEmitterBoxUpdateMpView ra;
    SoundEmitterBoxUpdateMpView rb;
    SoundEmitterBoxUpdateMpView v;
    vu0_q qa, qs, qv, qp;
    RandomBoxSoundVars *sub;
    f32 s;
    struct SoundSlot *slot;
    s32 n;

    { __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(*(vu0_v4 *)view_camera_mp_us)); }
    sub = self->pvars;
    s = self->radius;
    b.x = s;
    b.y = s;
    b.z = s;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(self->unk_40));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qs));
    a.w = 0;
    vec_rotate_by_matrix_us(&ra, &a, &self->unk_50);
    vec_rotate_by_matrix_us(&rb, &b, &self->unk_50);
    if (fabs_asm(rb.x) + 1.0f >= fabs_asm(ra.x)
        && fabs_asm(rb.y) + 1.0f >= fabs_asm(ra.y)
        && fabs_asm(rb.z) + 1.0f >= fabs_asm(ra.z)) {
        slot = (struct SoundSlot *)(mp_sound_state_us + (sub->slot << 7));
        if (slot->unk_100 == self && *(&slot->state) != 0) {
            return;
        }
        if (timer_tick_us(&sub->delay_timer) != 0) {
            n = sound_play_at_object_mp(sub->sound_index, 0, self, 0x400);
            sub->slot = n;
            if (n != -1) {
                v.x = rand_range_mp_us(-1.0f, 1.0f);
                v.y = rand_range_mp_us(-1.0f, 1.0f);
                v.z = rand_range_mp_us(-1.0f, 1.0f);
                vec_rotate_by_matrix_us(&v, &v, &self->unk_10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qv));
                *(vu0_q *)&((SoundEmitterBoxUpdateMp2MpSoundState *)(mp_sound_state_us + (sub->slot << 7)))->unk_E0 = *(vu0_q *)&v;
            }
            if (sub->max_delay > 0) {
                sub->delay_timer = (s32)((f32)(sub->min_delay + rand_below_mp_us(sub->max_delay - sub->min_delay)) * 60.0f);
            }
        } else {
            sub->slot = -1;
        }
    }
}
/* localdecomp:end func_L39_005735E0 */
