#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* NTSC-U version of `laser_emitter_model_update`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void copy_memory_aligned_us(void *, void *, s32);

/* localdecomp:start func_L04_003B95F0 */
extern void moby_anim_blend_us(struct Moby *, int, int, int);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} LaserEmitterModelUpdateDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} LaserEmitterModelRecordUnkB8;


/*
 * Makes a follower moby copy position, rotation and the 0x30 bytes from its parent, picks one of
 * two animations from a parent flag, and when near the first global point sets state byte 0x16.
 */
void laser_emitter_model_update_us(struct LaserEmitterModelRecord *a0) {
    u8 *p;
    if ((a0->mode_flags & 0x80) == 0) {
        p = a0->parent;
        *(vu0_q *)&a0->position = ((LaserEmitterModelUpdateDataView *)p)->unk_10;
        *(vu0_q *)&a0->rotation = ((LaserEmitterModelUpdateDataView *)p)->unk_F0;
        copy_memory_aligned_us(a0->matrix, p + 0xC0, 0x30);
        if (((LaserEmitterModelUpdateVars *)((LaserEmitterModelRecordUnkB8 *)a0->parent)->unk_68)->unk_18 != 0) {
            if (a0->cur_seq != 1) {
                moby_anim_blend_us((struct Moby *)a0, 1, 0, 10);
            }
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us((struct Moby *)a0, 0, 0, 10);
            }
        }
        if (a0->in_view != 0) {
            if (vec_distance_squared(camera_transform_marcadia_us, &a0->position) < 576.0f) {
                moby_ground_probe(a0);
                a0->shadow_range = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L04_003B95F0 */
