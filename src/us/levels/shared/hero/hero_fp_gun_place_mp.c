#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_006461B0. */
/* localdecomp:start func_L39_00643980 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_006461B0;

extern s32 D_001A5E5C __attribute__((section(".data")));
extern const f32 D_001DAA30_sda;
extern f32 D_L39_002462C4;
extern s32 frame_count_mp_us;
extern u8 D_L39_0049C990[];
extern u8 coll_hit_point_mp_us[];

extern void hero_hand_item_show_settled_mp(u8 *a, u8 *b);
extern s32 hero_camera_option_active_mp_us(void *);
extern void func_003C26C8(void *);
extern void func_00388E38(void *, void *);
extern void func_00388E58(void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern void func_003888F0(void *, void *, void *);
extern void func_00388BF0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_003BF360(void *, void *);
extern void func_003BEA80(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_003887C8(void *, void *);
extern void func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
extern void func_00388758(void *, void *, void *);

void func_L39_00643980(u8 *a) {
    u8 *m = *(u8 **)(a + 0x450);
    s32 st;
    s32 skip;
    u8 *ent;
    f32 k;
    f32 t;
    V4_006461B0 mtx[4];
    V4_006461B0 rot[4];
    V4_006461B0 pos;
    V4_006461B0 v90;
    V4_006461B0 vA0;

    if (m == 0) {
        return;
    }
    if (*(s16 *)(m + 0xAA) == 0x18AB) {
        hero_hand_item_show_settled_mp(a, m);
        return;
    }
    st = -1;
    if (*(s32 *)(a + 0x474) == 2) {
        st = *(s32 *)(a + 0x478);
    }
    if (st == 6 || st == 12) {
        skip = 1;
    } else {
        skip = 0;
    }
    if (skip) {
        *(u16 *)(m + 0x34) |= 1;
        m[0x31] = 0;
        if (*(void (**)(void *))(m + 0x64)) {
            (*(void (**)(void *))(m + 0x64))(m);
        }
        func_003C26C8(m);
        return;
    }
    if (*(s32 *)(a + 0x1310) != 2) {
        if (*(void (**)(void *))(m + 0x64)) {
            (*(void (**)(void *))(m + 0x64))(m);
        }
        func_003C26C8(m);
        return;
    }
    ent = D_L39_0049C990 + *(s32 *)(a + 0x478) * 128;
    k = 0.15f;
    if (D_001A5E5C == 2) {
        k = 0.1f;
    }
    func_00388E38(mtx, a + 0x11A0);
    mtx[3] = *(V4_006461B0 *)(a + 0x11D0);
    mtx[3].w = 1.0f;
    pos = *(V4_006461B0 *)ent;
    pos.x += *(f32 *)(a + 0x1318);
    pos.z -= k;
    pos.y += 0.05f;
    t = (0.02f < *(f32 *)(a + 0x1A4) ? D_L39_002462C4 : D_001DAA30_sda) * 0.017453292f * 0.016666668f;
    func_003BEBF8((f32 *)(a + 0x1324), t, 0.0069813174f);
    *(f32 *)(a + 0x1320) = func_00389380(*(f32 *)(a + 0x1320), *(f32 *)(a + 0x1324));
    pos.z += func_00388978(*(f32 *)(a + 0x1320)) * 0.02f;
    func_003888F0(m + 0x10, &pos, mtx);
    if (hero_camera_option_active_mp_us(a) == 0) {
        vec_add_ab(m + 0x10, m + 0x10, a + 0x180);
    }
    func_00388BF0(rot, ent + 0x10);
    func_00388EB8(m + 0xC0, mtx, rot);
    func_003BF360(m + 0xC0, m + 0xF0);
    func_003BEA80(a + 0x1160, m + 0xF0);
    *(f32 *)(m + 0xCC) = *(f32 *)(m + 0xDC) = *(f32 *)(m + 0xEC) = 0.0f;
    if (a[0x1A0B]) {
        m[0x31] = 0;
        *(u16 *)(m + 0x34) |= 1;
    } else {
        m[0x31] = 1;
        *(u16 *)(m + 0x34) &= 0xFFFE;
    }
    func_003C26C8(m);
    if (((u8)frame_count_mp_us ^ 1) & 1) {
        f32 s = 0.0009765625f;
        f32 h = *(f32 *)(m + 0xC) * s;

        func_003886E8(&v90, m, s);
        func_00388830(&vA0, m + 0xD0, h * -1.2f);
        vec_add_ab(&vA0, &vA0, &v90);
        if (func_003CE740(*(void **)(a + 0x2530), &vA0, 0, *(void **)(a + 0x2524), 0)) {
            *(f32 *)(a + 0x131C) = *(f32 *)(a + 0x1318) - h + func_003887C8(coll_hit_point_mp_us, &v90);
            if (*(f32 *)(a + 0x131C) > 0.0f) {
                *(f32 *)(a + 0x131C) = 0.0f;
            } else if (*(f32 *)(a + 0x131C) < -1.5f) {
                *(f32 *)(a + 0x131C) = -1.5f;
            }
        } else {
            *(f32 *)(a + 0x131C) = 0.0f;
        }
    }
    func_003BEC60((f32 *)(a + 0x1318), (f32 *)(a + 0x1314), *(f32 *)(a + 0x131C), 0.004166667f, 0.004166667f, 0.083333336f);
    if (*(s32 *)(a + 0x1310) == 2) {
        func_00388E58(a + 0x380, mtx);
        *(V4_006461B0 *)(a + 0x3B0) = mtx[0];
        *(V4_006461B0 *)(a + 0x3C0) = *(V4_006461B0 *)(*(u8 **)(a + 0x2530) + 0x10);
    } else {
        vu0_q qu;

        vec_sub_ba(a + 0x380, a + 0x12B0, a + 0x1180);
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(qu));
        *(vu0_q *)&v90 = qu;
        func_00388830(a + 0x380, a + 0x380, 1.0f);
        func_00388758(a + 0x390, a + 0x380, &v90);
        func_00388830(a + 0x390, a + 0x390, 1.0f);
        func_00388758(a + 0x3A0, a + 0x390, a + 0x380);
        func_003BF360(a + 0x380, a + 0x3C0);
        *(V4_006461B0 *)(a + 0x3B0) = *(V4_006461B0 *)(a + 0x380);
    }
    if (*(void (**)(void *))(m + 0x64)) {
        (*(void (**)(void *))(m + 0x64))(m);
    }
    func_00388E38(a + 0x1340, m + 0xC0);
    *(V4_006461B0 *)(a + 0x1370) = *(V4_006461B0 *)(m + 0x10);
}
/* localdecomp:end func_L39_00643980 */
