#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `laser_emitter_second_model_update` in
 * src/levels/shared/weapons/laser_emitter_model_update.c. Constants changed from PAL to NTSC-U: 8
 * -> 10.
 */
extern void copy_memory_aligned_us(void *, void *, s32);
extern void moby_anim_blend_us(struct Moby *, int, int, int);

/* localdecomp:start func_L04_003B9770 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} LaserEmitterModelUpdate2DataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} LaserEmitterSecondRecordUnkB8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} LaserEmitterSecondRecordUnkB8Unk68;


/* Makes an attached moby follow its parent (field +0xB8): copies position, rotation and matrix from
 * the parent, and blends animation 1 or 0 depending on a flag in the parent's vars. */
void laser_emitter_second_model_update_us(struct LaserEmitterSecondRecord *a0) {
    u8 *p;
    if ((a0->mode_flags & 0x80) == 0) {
        p = a0->parent;
        *(vu0_q *)&a0->position = ((LaserEmitterModelUpdate2DataView *)p)->unk_10;
        *(vu0_q *)&a0->rotation = ((LaserEmitterModelUpdate2DataView *)p)->unk_F0;
        copy_memory_aligned_us(a0->matrix, p + 0xC0, 0x30);
        if (((LaserEmitterSecondRecordUnkB8Unk68 *)((LaserEmitterSecondRecordUnkB8 *)a0->parent)->unk_68)->unk_18 != 0) {
            if (a0->cur_seq != 1) {
                moby_anim_blend_us((struct Moby *)a0, 1, 0, 10);
            }
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us((struct Moby *)a0, 0, 0, 10);
            }
        }
    }
}
/* localdecomp:end func_L04_003B9770 */
