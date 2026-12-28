#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_U_L14_0035C9C0 */
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 D_L14_001E20D8[];
extern void drop_piece_update(void);

/*
 * Breaks part idx off the moby: clears its bit, lowers the count of attached parts and throws it
 * out as a spinning drop in a random direction and speed.
 */
void bangle_break_off_us(struct Moby *obj, s32 idx) {
    f32 vec[3];
    f32 f20;
    f32 f21;
    u8 *r;
    s32 m = 1 << idx;

    obj->bangles &= ~m;
    ((u16 *)obj->pvar)[0x36 / 2]--;
    f20 = angle_add_us(rand_range_signed_us(90.0f, 120.0f) * DEG_TO_RAD(1.0f), D_L14_001E20D8[0]);
    f21 = rand_range_us(2.0f, 4.0f) * NTSC_FRAME_TIME;
    vec[0] = fast_cos_us(f20) * f21;
    vec[1] = fast_sin_us(f20) * f21;
    vec[2] = 0.0f;
    vec[2] = rand_range_us(5.0f, 8.0f) * NTSC_FRAME_TIME;
    r = debris_moby_spawn_us(obj, 1, obj->oclass, idx, &obj->position, &obj->rotation, vec, 0xFF, 10.0f, 15.0f, 0x50, 0, 0x80);
    if (r != 0)
        ((struct Moby *) r)->update = drop_piece_update;
}
/* localdecomp:end func_U_L14_0035C9C0 */
