#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/sound.h"

#include "vu0.h"
#include "structs/camera_types.h"
extern vu0_q D_L01_001E2A40_003ECFF0[];
extern s32 timer_tick_us(void *);
extern s32 rand_below_us(s32);
extern s32 level_sound_play_at_object(s32, s32, void *, s32);

/* localdecomp:start func_L01_003ECFF0 */


extern u8 D_001A30B0_003ECFF0[];
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} AmbientBoxRandomUpdateData;


/* Update of a box that plays one-shot sounds: while the listener is inside and the slot is free,
   each time the timer runs out it plays the sound at a random point of the box. */
void ambient_box_random_update_us(struct AmbientBoxRandomRecord *self) {
    CameraScriptedInitView a;
    CameraScriptedInitView b;
    CameraScriptedInitView ra;
    CameraScriptedInitView rb;
    CameraScriptedInitView v;
    vu0_q qa, qs, qv, qp;
    AmbientBoxRandomVars *sub;
    f32 s;
    struct SoundSlot *slot;
    s32 n;

    { __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(*(vu0_v4 *)D_L01_001E2A40_003ECFF0)); }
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
        slot = (struct SoundSlot *)(D_001A30B0_003ECFF0 + (sub->sound_slot << 7));
        if (slot->unk_100 == self && *(&slot->state) != 0) {
            return;
        }
        if (timer_tick_us(&sub->unk_0C) != 0) {
            n = level_sound_play_at_object(sub->sound_index, 0, self, 0x400);
            sub->sound_slot = n;
            if (n != -1) {
                v.x = rand_range_us(-1.0f, 1.0f);
                v.y = rand_range_us(-1.0f, 1.0f);
                v.z = rand_range_us(-1.0f, 1.0f);
                vec_rotate_by_matrix_us(&v, &v, &self->unk_10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qv));
                *(vu0_q *)&((AmbientBoxRandomUpdateData *)(D_001A30B0_003ECFF0 + (sub->sound_slot << 7)))->unk_E0 = *(vu0_q *)&v;
            }
            if (sub->unk_08 > 0) {
                sub->unk_0C = (s32)((f32)(sub->unk_04 + rand_below_us(sub->unk_08 - sub->unk_04)) * 60.0f);
            }
        } else {
            sub->sound_slot = -1;
        }
    }
}
/* localdecomp:end func_L01_003ECFF0 */
