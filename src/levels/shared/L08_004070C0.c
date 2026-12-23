#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L08_004070C0 */
typedef struct { u8 pad0[0x1A0]; u8 *mobys[1]; } G_4070C0;
extern G_4070C0 D_L08_001E6080_004070C0;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_003C4C18(void *, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void func_L08_00406AB0(void *, s32, s32, s32, f32, f32, f32);

/* Burst effect on entry idx of the moby table at D_L08_001E6080: two clouds of rising drift
   particles around its position plus an offset, then sparks all over its body in burst_color. */
void func_L08_004070C0(s32 index, vu0_v4 *offset, s32 count1, s32 count2, s32 life1, s32 life2, s32 color1, s32 color2, f32 size1, f32 size2, s32 burst_color) {
    u8 *moby;
    vu0_v4 base;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 center;
    s32 i;

    base = *offset;
    center = *offset;
    moby = D_L08_001E6080_004070C0.mobys[index];
    vec_add_ab(&center, moby + 0x10, &center);
    if (count1 > 0) {
        vu0_v4 *point_ptr = &point;
        vu0_v4 *velocity_ptr = &velocity;
        i = count1;
        do {
            point = center;
            func_003C4C18(point_ptr, 1.0f);
            qzero(&velocity);
            velocity.z = func_003824E0(0.0f, 0.030000001f);
            func_L01_0046C470(point_ptr, velocity_ptr, color1, size1 * func_003824E0(0.2f, 0.5f), life1, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    if (count2 > 0) {
        vu0_v4 *point_ptr = &point;
        vu0_v4 *velocity_ptr = &velocity;
        i = count2;
        do {
            point = center;
            func_003C4C18(point_ptr, 0.3f);
            qzero(&velocity);
            velocity.z = func_003824E0(0.0f, 0.010000001f);
            func_L01_0046C470(point_ptr, velocity_ptr, color2, size2 * func_003824E0(1.5f, 2.5f), life2, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    func_L08_00406AB0(moby, burst_color, burst_color, 10, 3.0f, 7.0f, 3.0f);
}
/* localdecomp:end func_L08_004070C0 */
