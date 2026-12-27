#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L01_00446A00 */
#include "vu0.h"

extern SprayTextureTable D_L01_00221118_00446A00;
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern u8 *func_L01_0046DCB8_00446A00(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00444800_00446A00(void *, s32, void *, void *, f32);

/* Sprays sprite particles from a moby's volumes: one per volume record, or else from up to 8
   random points inside them. Each gets a small random velocity added to drift and a life between
   min_life and max_life (in 60ths). */
void moby_volume_spray_us(void *obj, vu0_v4 *pos, void *mask, s32 arg3, s32 lo, s32 hi) {
    vu0_v4 a, b, c, d;
    vu0_v4 pts[8];
    s32 count;
    s32 n;
    s32 i;
    f32 r1, r2;
    u8 *q;
    SprayVolume *p;

    count = moby_shadow_shapes_build_to_us(obj, 0);
    if (count) {
        p = (SprayVolume *)0x70000000;
        for (n = 0; n < count; n++, p++) {
            if (p->b.w == 0.0f) {
                a = p->a;
                a.w = 1.0f;
                r1 = rand_angle_us();
                r2 = rand_angle_us();
                dir_from_angles_us(&c, 0.0066666672f, r1, r2);
                vec_add_ab(&c, &c, pos);
                c.z += 0.0066666672f;
                rand_direction_us(&b, 0.0f, p->a.w);
                vec_add_ab(&a, &a, &b);
                q = func_L01_0046DCB8_00446A00(&a, &c, rand_int_us(lo, hi), arg3, rand_below_us(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
                if (q) {
                    q[3] = 0x48;
                    q[2] = D_L01_00221118_00446A00.tex[rand_below_us(4)];
                }
            } else {
                a = p->a;
                b = p->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp_us(&c, &a, &b, rand_range_us(0.0f, 1.0f));
                c.x += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.y += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.z += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                r1 = rand_angle_us();
                r2 = rand_angle_us();
                dir_from_angles_us(&d, 0.0066666672f, r1, r2);
                vec_add_ab(&d, &d, pos);
                d.z += 0.0066666672f;
                q = func_L01_0046DCB8_00446A00(&c, &d, rand_int_us(lo, hi), arg3, rand_below_us(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
                if (q) {
                    q[3] = 0x48;
                    q[2] = D_L01_00221118_00446A00.tex[rand_below_us(4)];
                }
            }
        }
    } else {
        count = func_L01_00444800_00446A00(obj, 8, pts, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                r1 = rand_angle_us();
                r2 = rand_angle_us();
                dir_from_angles_us(&a, 0.0066666672f, r1, r2);
                vec_add_ab(&a, &a, pos);
                a.z += 0.0066666672f;
                q = func_L01_0046DCB8_00446A00(&pts[i], &a, rand_int_us(lo, hi), arg3, rand_below_us(10), 0x2F, 0, 42000.0f, 84000.0f, 0.0f, 1);
                if (q) {
                    q[3] = 0x48;
                    q[2] = D_L01_00221118_00446A00.tex[rand_below_us(4)];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00446A00 */
