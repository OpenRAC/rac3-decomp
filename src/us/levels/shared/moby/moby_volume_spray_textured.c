#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `moby_volume_spray_textured`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667, 0.004 -> 0.00333333, 0.036 -> 0.03, frame counts not scaled by 5/6; the last loop
 * draws its own s1/s2.
 */
#include "vu0.h"
#include "structs/moby_types.h"

extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern f32 rand_angle_us(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 rand_range_us(f32, f32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern u8 *func_L01_004713C8_0044A030(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00447938_0044A030(void *, s32, void *, void *, f32);

/* localdecomp:start func_L01_00446E68 */
extern u8 *D_L01_00221098_0044A030[];

/* Sprays sprite particles from a moby's volumes like `moby_volume_spray`, with the texture picked
   by index and offset, the random speed scaled by strength, and type as the blend mode (0 picks
   one at random). */
void moby_volume_spray_textured_us(void *obj, vu0_v4 *pos, void *mask, s32 arg3, s32 lo, s32 hi, s32 index, s32 offset, f32 strength, s32 type) {
    vu0_v4 a, b, c, d;
    vu0_v4 pts[8];
    s32 count;
    s32 n, i;
    f32 r1, r2;
    f32 s1, s2;
    u8 *q;
    TexturedSprayVolume *p;

    count = moby_shadow_shapes_build_to_us(obj, 0);
    if (count) {
        p = (TexturedSprayVolume *)0x70000000;
        for (n = 0; n < count; n++, p++) {
            if (p->b.w == 0.0f) {
                a = p->a;
                a.w = 1.0f;
                rand_direction_us(&b, 0.0f, p->a.w);
                vec_add_ba(&a, &a, &b);
                r1 = rand_angle_us();
                r2 = rand_angle_us();
                fe_func_00382760(&c, strength * 0.0166666675f, r1, r2);
                vec_add_ab(&c, &c, pos);
                c.z += 0.00333333365f;
                q = func_L01_004713C8_0044A030(&a, &c, fe_func_00382498(lo, hi), arg3, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (q) {
                    q[3] = type ? type : (fe_func_00382468(2) ? 0x48 : 0x44);
                    q[2] = D_L01_00221098_0044A030[index][offset];
                }
            } else {
                a = p->a;
                b = p->b;
                a.w = 1.0f;
                b.w = 1.0f;
                fe_func_0038CDF8(&c, &a, &b, rand_range_us(0.0f, 1.0f));
                c.x += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.y += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.z += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                r1 = rand_angle_us();
                r2 = rand_angle_us();
                fe_func_00382760(&d, strength * 0.0166666675f, r1, r2);
                vec_add_ab(&d, &d, pos);
                d.z += 0.00333333365f;
                q = func_L01_004713C8_0044A030(&c, &d, fe_func_00382498(lo, hi), arg3, 1, 0x2F, 0, 63000.00390625f, 126000.0078125f, 0.0f, 1);
                if (q) {
                    q[3] = type ? type : (fe_func_00382468(3) ? 0x48 : 0x44);
                    q[2] = D_L01_00221098_0044A030[index][offset];
                }
            }
        }
    } else {
        count = func_L01_00447938_0044A030(obj, 8, pts, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                s1 = rand_angle_us();
                s2 = rand_angle_us();
                fe_func_00382760(&a, 0.0300000012f, s1, s2);
                vec_add_ab(&a, &a, pos);
                a.z += 0.00666666729f;
                q = func_L01_004713C8_0044A030(&pts[i], &a, fe_func_00382498(12, 18), arg3, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (q) {
                    q[3] = type ? type : (fe_func_00382468(2) ? 0x48 : 0x44);
                    q[2] = D_L01_00221098_0044A030[index][offset];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00446E68 */
