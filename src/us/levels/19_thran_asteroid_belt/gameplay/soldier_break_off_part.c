#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `soldier_break_off_part` in
 * src/levels/19_thran_asteroid_belt/gameplay/soldier_damage_update.c. Constants changed from PAL
 * to NTSC-U: 0.02 -> 0.0166667.
 */
extern void soldier_break_off_part_us(struct Moby *a0, s32 a1);

/* localdecomp:start func_L19_003B0CD8 */
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 D_L19_001E2098_003B0CD8[];
extern void drop_piece_update(void);

/*
 * If bit idx of the moby's flag word is set, clears it and spawns a drop moby with a random
 * upward-and-sideways velocity, setting its function pointer to `drop_piece_update`.
 */
void soldier_break_off_part_us(struct Moby *obj, s32 idx) {
    f32 vec[3];
    f32 f20;
    f32 f21;
    u8 *r;
    s32 m = 1 << idx;

    if (obj->bangles & m) {
        obj->bangles &= ~m;
        f20 = angle_add_us(rand_range_signed_us(90.0f, 120.0f) * DEG_TO_RAD(1.0f), D_L19_001E2098_003B0CD8[0]);
        f21 = rand_range_us(2.0f, 4.0f) * NTSC_FRAME_TIME;
        vec[0] = fast_cos_us(f20) * f21;
        vec[1] = fast_sin_us(f20) * f21;
        vec[2] = 0.0f;
        vec[2] = rand_range_us(5.0f, 8.0f) * NTSC_FRAME_TIME;
        r = debris_moby_spawn_us(obj, 1, obj->oclass, idx, &obj->position, &obj->rotation, vec, 0xFF, 90.0f, 15.0f, 0xB4, 0, 0x80);
        if (r != 0)
            ((struct Moby *) r)->update = drop_piece_update;
    }
}
/* localdecomp:end func_L19_003B0CD8 */
