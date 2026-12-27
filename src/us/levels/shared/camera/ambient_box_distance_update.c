#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/sound.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern s32 level_sound_play_at_object(s32, s32, void *, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/camera_types.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_003ED7C8 */
#include "vu0.h"


extern s32 D_L01_001DFBEC;
extern u8 D_L01_001E2A40_003ED7C8[];
extern u8 sound_slots_base_us[];
extern u8 sound_slot_positions[];
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern s32 func_0039EA60(void *, s32, f32, f32, f32);
extern s32 sound_set_volume_us(u32, s32);
extern s32 rand_below_us(s32);


/* Update of a box sound whose volume follows distance: full inside the box, falling off with the
   distance from the box outside it, and stopped beyond the box's bounding radius. */
void ambient_box_distance_update_us(struct AmbientBoxDistanceRecord *self) {
    struct AmbientBoxDistanceVars *sub = self->pvars;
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

    s.z = s.y = s.x = self->unk_0C;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L01_001E2A40_003ED7C8));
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
            id = ((AmbientBoxDistanceUpdateView *)D_L01_001DFBEC)[sub->sound_index].volume;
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
            id = func_0039EA60(&((AmbientBoxDistanceUpdateView *)D_L01_001DFBEC)[sub->sound_index], 0, lv, r, lw);
        }
        if (((AmbientBoxDistanceUpdateView *)D_L01_001DFBEC)[sub->sound_index].unk_18) {
            flags = 0x14;
        }
        slot = sound_slots_base_us + (sub->sound << 7);
        if (slot->unk_100 != self || slot->state == 0) {
            if (timer_tick_us(&sub->timer)) {
                sub->sound = level_sound_play_at_object(sub->sound_index, flags, self, id);
                if (sub->unk_08 > 0) {
                    sub->timer = (s32)((sub->unk_04 + rand_below_us(sub->unk_08 - sub->unk_04)) * 60.0f);
                }
            } else {
                sub->sound = -1;
            }
        }
        if (sub->sound != -1) {
            sound_set_volume_us(sub->sound, id);
            vec_rotate_by_matrix_us(&d, &v, &self->unk_10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(d));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(d) : "j"(pr));
            }
            ((SoundSlotPositionEntry *)sound_slot_positions)[sub->sound].unk_00 = *(vu0_q *)&d;
        }
    } else {
        s32 index = sub->sound;
        if (index != -1) {
            struct SoundSlot *slot2 = sound_slots_base_us + (index << 7);
            if (slot2->unk_100 == self && slot2->state) {
                sound_stop_us(index);
            }
        }
        sub->sound = -1;
    }
}
/* localdecomp:end func_L01_003ED7C8 */
