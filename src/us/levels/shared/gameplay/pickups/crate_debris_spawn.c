#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_00451FE0: the 60 Hz step 1/60 for PAL's 0.02. Own file line (no -fopt-stack), sq saves. */
/* localdecomp:start func_L01_0044ED60 */
extern void moby_class_bangles(void *, s32 *, s32 *);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_003888C8(void *, void *, void *);
extern s32 level_custom_gravity_us;
extern s32 func_0037E208(s32, s32);
extern u8 *func_L01_003F5830(void *, s32, s32, s32, void *, void *, void *, f32, f32, u8, s32, s32, s32);
typedef void (*Fn_00451FE0)(s32, s32 *, s32, s32, s32, f32, f32);
extern Fn_00451FE0 *class_vtable_get_kind0(s32, s32);
extern void arc_effect_spawn(s32, s32 *, s32, s32, s32, f32);

void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);

void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k) {
    s32 ids[15];
    vu0_v4 vec;
    s32 n0, n1;
    /* FAKEMATCH: count pinned to $s4 and i to $s3, so i's init is the move $s3,$s4 copy as retail */
    register s32 count __asm__("$20") = 0;
    register s32 i __asm__("$19");
    f32 ang, scale, r;
    Fn_00451FE0 *cb;
    u8 type = e;

    /* FAKEMATCH: empty asm hides count's constant 0 so i = count stays a register copy; do-while drops the entry test */
    __asm__("" : "+r"(count));
    i = count;
    do {
        if (((a >> i) ^ 1) & 1) {
            continue;
        }
        moby_class_bangles(m, &n0, &n1);
        ang = func_0037E2A8();
        scale = func_0037E250(x1, x2) * 0.016666668f;
        vec.x = func_00388960(ang) * scale;
        vec.y = func_00388978(ang) * scale;
        vec.z = 0.0f;
        vec.z = func_0037E250(x3, x4) * 0.016666668f;
        if (level_custom_gravity_us) {
            func_003888C8(&vec, &vec, (u8 *)m + 0xC0);
        }
        vec_add_ab(&vec, &vec, b);
        if (x6 == -1.0f) {
            x6 = func_0037E250(90.0f, 270.0f);
        }
        if (x5 == -1.0f) {
            r = func_0037E250(10.0f, 20.0f);
        } else {
            r = func_0037E250(x5 * 0.7f, x5 * 1.3f);
        }
        x5 = r;
        f = f > 180 ? func_0037E208(180, f) : f;
        ids[i] = (s32)func_L01_003F5830(m, 2, *(s16 *)((u8 *)m + 0xAA), i, (u8 *)m + 0x10, (u8 *)m + 0xF0,
                                        &vec, x6, r, type, f, g, 0x80);
        if (ids[i]) {
            count++;
        }
    } while (++i < 15);
    if (c) {
        cb = class_vtable_get_kind0(0x1CD7, 4);
        if (cb) {
            (*cb)(count, ids, d, 7, 5, x0, -100000.0f);
        }
    }
    if (h) {
        arc_effect_spawn(count, ids, h, k, 30, one);
    }
}
/* localdecomp:end func_L01_0044ED60 */
