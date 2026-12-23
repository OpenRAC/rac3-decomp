#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00413B68 (src/levels/shared/L01_00412FE0.c). */
#include "common.h"
#include "vu0.h"
extern void fps_cam_place_us(void *, void *, void *);
extern f32 fps_cam_probe_radius_us;
extern void fps_cam_place_us(void *, void *, void *);

/* localdecomp:start func_L01_00411538 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00413B68;
typedef struct { u8 pad0[0x18]; u8 *f18; u8 pad1C[4]; V_00413B68 v20; V_00413B68 v30; } FpsCamCollResult;
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern void func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 func_003CF790(void *, s32, f32, void *, void *);
extern f32 func_003887C8(void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern f32 fps_cam_probe_radius_us;
extern f32 fps_cam_end_sphere_radius_us;
__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6534, 4");
extern FpsCamCollResult coll_result_us;

void fps_cam_place_us(void *o_, void *a, void *b) {
    u8 *o = o_;
    V_00413B68 v0;
    V_00413B68 v10;
    V_00413B68 v20;
    V_00413B68 v30;
    V_00413B68 v40;
    V_00413B68 v50;
    V_00413B68 v60;
    V_00413B68 m70[3];
    f32 d;
    f32 len;
    f32 t;
    V_00413B68 *pv0 = &v0;
    V_00413B68 *pv10 = &v10;

    v0 = *(V_00413B68 *)a;
    v10 = *(V_00413B68 *)b;
    v30 = v0;
    vec_sub_ab(&v20, &v0, &v10);
    d = func_00388730(&v20, &v20);
    len = func_00388770(o + 0xC0);
    if (fabs_asm(d) > 0.01f) {
        t = coll_sphere_cast(pv10, &v0, 0x84, fps_cam_probe_radius_us, *(void **)(o + 0xBC));
        if (t < 1.0f) {
            if (coll_result_us.f18 == 0 || t > 0.0f) {
                v0 = coll_result_us.v30;
            }
        }
    }
    if (len == 0.0f) {
        *(V_00413B68 *)(o + 0x30) = *pv0;
        return;
    }
    if (*(u16 *)(o + 0xE0) & 4) {
        *(u16 *)(o + 0xE0) &= ~4;
        func_003BEC60((f32 *)(o + 0x124), o + 0x128, 0.0f, 0.0222222228f, 0.0444444455f, 1.33333337f);
    } else {
        func_003888C8(&v50, o + 0xC0, o);
        func_00388830(&v50, &v50, len + 0.5f);
        vec_add_ab(&v50, &v50, &v30);
        if (func_003CE740(pv0, &v50, 4, *(void **)(o + 0xBC), 0) != 0) {
            *(vu0_q *)&v60 = *(vu0_q *)&coll_result_us.v20;
            if (coll_result_us.f18 != 0 && *(s16 *)(coll_result_us.f18 + 0xAA) != 0xD54 && func_003CF790(o + 0x30, 0, 0.51f, *(void **)(o + 0xBC), 0) != 0) {
                len = func_003887C8(&v30, &v60) - 0.5f;
            } else if (func_003CE740(pv0, &v50, 2, *(void **)(o + 0xBC), 0) != 0) {
                len = func_003887C8(&v30, &coll_result_us.v20) - 0.5f;
            }
            if (len < 0.0f) {
                *(V_00413B68 *)(o + 0x30) = *pv0;
                return;
            }
        }
        if (len < *(f32 *)(o + 0x124)) {
            *(f32 *)(o + 0x124) = len;
            *(f32 *)(o + 0x128) = 0.0f;
        } else if (len > *(f32 *)(o + 0x124)) {
            if (*(f32 *)(o + 0x128) < 0.0f) {
                *(f32 *)(o + 0x128) = 0.0f;
            }
            func_003BEC60((f32 *)(o + 0x124), o + 0x128, len, 0.00555555569f, 0.00555555569f, 0.333333343f);
        }
    }
    func_003888C8(o + 0x30, o + 0xC0, o);
    func_00388830(&v40, o + 0x30, *(f32 *)(o + 0x124) - 1.0f);
    func_00388830(o + 0x30, o + 0x30, *(f32 *)(o + 0x124));
    vec_add_ba(o + 0x30, o + 0x30, &v30);
    vec_add_ba(&v40, &v40, pv0);
    if (coll_sphere_cast(&v40, o + 0x30, 0x104, fps_cam_end_sphere_radius_us, *(void **)(o + 0xBC)) < 1.0f) {
        *(vu0_q *)(o + 0x30) = *(vu0_q *)&coll_result_us.v30;
    }
    func_00388BD0(m70, o + 0xD0);
    func_00388EB8(o, o, m70);
}
/* localdecomp:end func_L01_00411538 */
