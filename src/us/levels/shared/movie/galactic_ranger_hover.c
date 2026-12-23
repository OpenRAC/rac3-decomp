#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003CBB40 (src/levels/shared/L01_003C8DE8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define Q128(p, o) (*(vu0_q *)((u8 *)(p) + (o)))
extern void galactic_ranger_hover(u8 *, u8 *);
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
#include "vu0.h"

/* localdecomp:start func_L01_003CA2A8 */
extern u8 hero_us[];
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_003887A0(void *);
extern void func_003BEE20(f32 *, f32, f32, f32, f32);
extern f32 func_003BE7F0(void *, s32, void *, f32);

void galactic_ranger_hover(u8 *obj, u8 *q) {
    vu0_v4 t;
    vu0_v4 d;
    vu0_v4 u;
    vu0_v4 n;
    f32 x;
    f32 old;
    f32 l;
    f32 ad;
    u8 *h;

    t.x = func_00388960(*(f32 *)(q + 0x488)) * *(f32 *)(q + 0x48C);
    t.y = func_00388978(*(f32 *)(q + 0x488)) * *(f32 *)(q + 0x48C);
    t.z = 0.0f;
    vec_add_ab(&t, &t, q + 0x4B0);
    old = *(f32 *)(q + 0x238);
    vec_sub_ab(&d, &t, obj + 0x10);
    *(f32 *)(q + 0x238) = 0.0f;
    d.z = 0.0f;
    func_00388830(&u, &d, 1.0f);
    func_00388758(&n, &u, obj + 0xE0);
    func_00388830(&n, &n, 1.0f);
    x = func_00388730(&n, q + 0x230);
    if (0.000972222246f < x) {
        x = 0.000972222246f;
    } else if (x < -0.000972222246f) {
        x = -0.000972222246f;
    }
    func_00388830(&n, &n, x);
    vec_sub_ba(q + 0x230, q + 0x230, &n);
    l = func_003887A0(&d);
    x = func_003887A0(q + 0x230);
    func_003BEE20(&x, l, 0.00194444449f, 0.00111111114f, 0.100000009f);
    func_00388830(&u, &d, 0.00194444449f);
    vec_add_ab(q + 0x230, q + 0x230, &u);
    if (x < func_003887A0(q + 0x230)) {
        func_00388830(q + 0x230, q + 0x230, x);
    }
    if (obj[0x20] == 0x13) {
        *(f32 *)(q + 0x238) = old + 0.027777778f;
        if (-0.0833333358f < *(f32 *)(q + 0x238))
            *(f32 *)(q + 0x238) = -0.0833333358f;
    } else {
        *(f32 *)(q + 0x238) = old;
        h = hero_us;
        if (*(s32 *)(h + 0x25C4) == 0xB0 && (ad = fabs_asm(*(f32 *)(h + 0x88) - *(f32 *)(obj + 0x18))) < 2.25f) {
            if (*(f32 *)(obj + 0x18) < *(f32 *)(h + 0x88)) {
                *(f32 *)(q + 0x238) = old - 0.013888889f;
                if (*(f32 *)(q + 0x238) < -0.216666669f)
                    *(f32 *)(q + 0x238) = -0.216666669f;
            } else {
                *(f32 *)(q + 0x238) = old + 0.013888889f;
                if (-0.150000006f < *(f32 *)(q + 0x238))
                    *(f32 *)(q + 0x238) = -0.150000006f;
            }
        } else if (*(s32 *)(h + 0x25C4) == 0xB0 && 10.0f < ad) {
            if (*(f32 *)(obj + 0x18) < *(f32 *)(h + 0x88)) {
                *(f32 *)(q + 0x238) = old + 0.013888889f;
                if (-0.150000006f < *(f32 *)(q + 0x238))
                    *(f32 *)(q + 0x238) = -0.150000006f;
            } else {
                *(f32 *)(q + 0x238) = old - 0.013888889f;
                if (*(f32 *)(q + 0x238) < -0.216666669f)
                    *(f32 *)(q + 0x238) = -0.216666669f;
            }
        } else {
            *(f32 *)(q + 0x238) = *(f32 *)(q + 0x238) - 0.013888889f;
            if (*(f32 *)(q + 0x238) < -0.183333337f)
                *(f32 *)(q + 0x238) = -0.183333337f;
        }
    }
    vec_add_ba(obj + 0x10, obj + 0x10, q + 0x230);
    *(f32 *)(q + 0x220) = func_003BE7F0(obj + 0x10, 0, 0, 0.5f);
}
/* localdecomp:end func_L01_003CA2A8 */
