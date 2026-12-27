#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"

/* localdecomp:start func_L20_0043FFF0 */
extern s32 final_boss_scene_frame_us[];
extern void vec_set_length_us(u8 *, u8 *, f32);

/* Scales the moby's two matrix rows by t, the position of the value at `final_boss_scene_frame_us` between a1
 * and a2, and its third row by 2 - t; does nothing when the value is outside the range or a0 is
 * null. */
void final_boss_scene_moby_scale_in_us(u8 *a0, s32 a1, s32 a2) {
    s32 cur = final_boss_scene_frame_us[0];
    f32 t;
    u8 *p;
    u8 *q;
    s32 i;

    if (cur < a1) {
        return;
    }
    if (a2 < cur) {
        return;
    }
    t = (f32)(cur - a1) / (f32)(a2 - a1);
    if (a0 != 0) {
        q = a0 + 0xE0;
        p = a0 + 0xC0;
        for (i = 1; i >= 0; i--) {
            vec_set_length_us(p, p, t);
            p += 0x10;
        }
        vec_set_length_us(q, q, (1.0f - t) + 1.0f);
    }
}
/* localdecomp:end func_L20_0043FFF0 */
