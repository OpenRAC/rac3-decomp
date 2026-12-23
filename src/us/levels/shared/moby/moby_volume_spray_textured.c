#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0044A030 (src/levels/shared/L01_0044A030.c): 0.02 -> 0.0166667, 0.004 -> 0.00333333, 0.036 -> 0.03, frame counts not scaled by 5/6; the last loop draws its own s1/s2 */
#include "vu0.h"

typedef struct {
    vu0_v4 a;
    vu0_v4 b;
} TexturedSprayVolume;
extern s32 fe_func_003C2B88(void *, s32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void fe_func_00382580(void *, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern u8 *func_L01_004713C8_0044A030(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00447938_0044A030(void *, s32, void *, void *, f32);

/* localdecomp:start func_L01_00446E68 */
extern u8 *D_L01_00221098_0044A030[];

void moby_volume_spray_textured_us(void *obj, vu0_v4 *pos, void *arg2, s32 arg3, s32 lo, s32 hi, s32 index, s32 offset, f32 strength, s32 type) {
    vu0_v4 a, b, c, d;
    vu0_v4 pts[8];
    s32 count;
    s32 n, i;
    f32 r1, r2;
    f32 s1, s2;
    u8 *q;
    TexturedSprayVolume *p;

    count = fe_func_003C2B88(obj, 0);
    if (count) {
        p = (TexturedSprayVolume *)0x70000000;
        for (n = 0; n < count; n++, p++) {
            if (p->b.w == 0.0f) {
                *(vu0_q *)&a = *(vu0_q *)&p->a;
                a.w = 1.0f;
                fe_func_00382580(&b, 0.0f, p->a.w);
                vec_add_ba(&a, &a, &b);
                r1 = fe_func_00382538();
                r2 = fe_func_00382538();
                fe_func_00382760(&c, strength * 0.0166666675f, r1, r2);
                vec_add_ab(&c, &c, pos);
                c.z += 0.00333333365f;
                q = func_L01_004713C8_0044A030(&a, &c, fe_func_00382498(lo, hi), arg3, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (q) {
                    q[3] = type ? type : (fe_func_00382468(2) ? 0x48 : 0x44);
                    q[2] = D_L01_00221098_0044A030[index][offset];
                }
            } else {
                *(vu0_q *)&a = *(vu0_q *)&p->a;
                *(vu0_q *)&b = *(vu0_q *)&p->b;
                a.w = 1.0f;
                b.w = 1.0f;
                fe_func_0038CDF8(&c, &a, &b, fe_func_003824E0(0.0f, 1.0f));
                c.x += fe_func_003824E0(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.y += fe_func_003824E0(-p->a.w * 0.4f, p->a.w * 0.4f);
                c.z += fe_func_003824E0(-p->a.w * 0.4f, p->a.w * 0.4f);
                r1 = fe_func_00382538();
                r2 = fe_func_00382538();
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
        count = func_L01_00447938_0044A030(obj, 8, pts, arg2, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                s1 = fe_func_00382538();
                s2 = fe_func_00382538();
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
