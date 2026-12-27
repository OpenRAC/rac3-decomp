#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/sound.h"

#include "vu0.h"
extern vu0_q D_L01_001E2A40_003EE200[];
extern u8 *D_L01_001DFBEC;
extern s32 timer_tick_us(void *);
extern s32 rand_below_us(s32);
extern s32 level_sound_play_at_object(s32, s32, void *, s32);
extern void sound_stop_us(s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* localdecomp:start func_L01_003EE200 */
extern u8 D_001A30B0_003EE200[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad_19[0x7];
} AmbientBoxLoopUpdateDataEntry;


/* Update of a box-shaped looping sound: plays it while the listener is inside, retrying after a
   random delay, and stops it outside. */
void ambient_box_loop_update_us(struct AmbientBoxLoopRecord2 *self) {
    struct AmbientBoxLoopVars *sub = self->pvars;
    vu0_v4 d;
    vu0_v4 l;
    s32 flags = 0x19;
    struct AmbientBoxLoopRecord *slot;

    vec_sub_ab(&d, D_L01_001E2A40_003EE200, &self->unk_40);
    d.w = 0.0f;
    vec_rotate_by_matrix_us(&l, &d, &self->unk_50);
    if (fabs_asm(l.x) <= 1.0f && fabs_asm(l.y) <= 1.0f && fabs_asm(l.z) <= 1.0f) {
        if (((AmbientBoxLoopUpdateDataEntry *)D_L01_001DFBEC)[sub->sound_index].unk_18) flags |= 4;
        slot = D_001A30B0_003EE200 + (sub->sound << 7);
        if (slot->unk_100 != self || !slot->unk_D0) {
            if (timer_tick_us(&sub->timer)) {
                sub->sound = level_sound_play_at_object(sub->sound_index, flags, self, 0x400);
                if (sub->unk_08 > 0) {
                    sub->timer = (s32)((sub->unk_04 + rand_below_us(sub->unk_08 - sub->unk_04)) * 60.0f);
                }
            } else {
                sub->sound = -1;
            }
        } else {
            slot->flags = flags;
        }
    } else {
        s32 index = sub->sound;
        if (index != -1) {
            struct SoundSlot *slot2 = D_001A30B0_003EE200 + (index << 7);
            if (slot2->unk_100 == self && slot2->state) sound_stop_us(index);
        }
        sub->sound = -1;
    }
}
/* localdecomp:end func_L01_003EE200 */
