#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0055F8D8 (src/levels/shared/L39_0055F8D8.c). */
/* localdecomp:start func_L39_0055EE28 */
#include "vu0.h"
typedef struct { f32 x, y, z; s32 w; } __attribute__((aligned(16))) V_0055F8D8;
typedef struct {
    u8 pad0[0x1F8];
    f32 f1F8[1];
} T_0055F8D8;
__asm__(".extern D_L39_0024B4F0, 4");
__asm__(".extern D_L39_0024B50C_0055EE28, 4");
__asm__(".extern D_L39_0024B510_0055EE28, 4");
extern f32 D_L39_0024B4F0;
extern f32 D_L39_0024B50C_0055EE28;
extern f32 D_L39_0024B510_0055EE28;
extern T_0055F8D8 D_L39_00352A40;
extern void func_003BDA38(u8 *, s32, f32 *);
extern s32 moby_get_guber(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886E8(f32 *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003887A0(void *);

void func_L39_0055EE28(void *a0, u8 *a1) {
    V_0055F8D8 v;
    V_0055F8D8 pos;
    V_0055F8D8 d;
    V_0055F8D8 q;
    u8 *r;
    u8 *m;
    f32 dist;
    f32 off;
    f32 len;
    s32 i;

    m = 0;
    q.x = ((f32 *)*(void **)(a1 + 0x220))[0] * 0.0009765625f;
    q.y = ((f32 *)*(void **)(a1 + 0x220))[1] * 0.0009765625f;
    q.z = ((f32 *)*(void **)(a1 + 0x220))[2] * 0.0009765625f;
    q.w = 0;
    func_003BDA38(a0, 2, &v.x);
    pos = q;
    r = (u8 *)moby_get_guber(*(void **)(a1 + 0x220));
    if (r != 0 && (r[3] & 0xF) == 0) {
        m = r;
    }
    if (m != 0) {
        dist = 23.0f;
        if (vec_distance_squared(&q, &v) < 4.0f) {
            dist = 15.0f;
        }
        dist = dist + dist * *(f32 *)(a1 + 0x218);
        i = *(s32 *)(a1 + 0x22C);
        if (i >= 0) {
            off = D_L39_00352A40.f1F8[i];
        } else {
            off = 0.0f;
        }
        len = func_003887C8(&q, &v);
        func_003886E8(&d.x, m + 0x140, len / (dist * 0.016666668f));
        func_003886E8(&d.x, &d, off);
        vec_add_ab(&pos, &pos, &d);
    }
    vec_sub_ab(&d, &pos, &v);
    *(f32 *)(a1 + 0x210) = func_00389380(func_00388A28(d.x, d.y), D_L39_0024B4F0 * 0.017453292f);
    *(f32 *)(a1 + 0x214) = -func_00388A28(func_003887A0(&d), d.z);
    if (*(s32 *)(a1 + 0x230) != 0) {
        if (D_L39_0024B510_0055EE28 < *(f32 *)(a1 + 0x214)) {
            *(f32 *)(a1 + 0x214) = D_L39_0024B510_0055EE28;
        }
        if (*(f32 *)(a1 + 0x214) < D_L39_0024B50C_0055EE28) {
            *(f32 *)(a1 + 0x214) = D_L39_0024B50C_0055EE28;
        }
    }
}
/* localdecomp:end func_L39_0055EE28 */
