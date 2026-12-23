#include "common.h"
#include "vu0.h"

/* func_L01_00451FE0 on its own file line (no -fopt-stack) with an sq_ra_funcs row: retail saves with sq. */
/* localdecomp:start func_L01_00451FE0 */
extern void func_L01_00439880(void *, s32 *, s32 *);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D000(void *, void *, void *);
extern s32 D_L01_001D673C;
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, f32, f32, u8, s32, s32, s32);
typedef void (*Fn_00451FE0)(s32, s32 *, s32, s32, s32, f32, f32);
extern Fn_00451FE0 *func_L01_0043B548(s32, s32);
extern void func_L01_003D4C08(s32, s32 *, s32, s32, s32, f32);

void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);

/* Throws up to 15 pieces off a broken moby, one for each set bit of the mask, each with a random
   heading and a speed and rise from the given ranges (in units of 0.02 per frame). The pieces
   spawned are then optionally handed to a class callback and to func_L01_003D4C08. */
void func_L01_00451FE0(void *parent, s32 piece_mask, void *base_velocity, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, s32 e,
                          f32 x5, f32 x6, s32 life, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k) {
    s32 pieces[15];
    vu0_v4 velocity;
    s32 n0, n1;
    /* FAKEMATCH: count pinned to $s4 and i to $s3, so i's init is the move $s3,$s4 copy as retail */
    register s32 count __asm__("$20") = 0;
    register s32 i __asm__("$19");
    f32 heading, scale, r;
    Fn_00451FE0 *callback;
    u8 type = e;

    /* FAKEMATCH: empty asm hides count's constant 0 so i = count stays a register copy; do-while drops the entry test */
    __asm__("" : "+r"(count));
    i = count;
    do {
        if (((piece_mask >> i) ^ 1) & 1) {
            continue;
        }
        func_L01_00439880(parent, &n0, &n1);
        heading = func_00382538();
        scale = func_003824E0(speed_min, speed_max) * 0.020000001f;
        velocity.x = func_0038D098(heading) * scale;
        velocity.y = func_0038D0B0(heading) * scale;
        velocity.z = 0.0f;
        velocity.z = func_003824E0(rise_min, rise_max) * 0.020000001f;
        if (D_L01_001D673C) {
            func_0038D000(&velocity, &velocity, (u8 *)parent + 0xC0);
        }
        vec_add_ab(&velocity, &velocity, base_velocity);
        if (x6 == -1.0f) {
            x6 = func_003824E0(90.0f, 270.0f);
        }
        if (x5 == -1.0f) {
            r = func_003824E0(10.0f, 20.0f);
        } else {
            r = func_003824E0(x5 * 0.7f, x5 * 1.3f);
        }
        x5 = r;
        life = life > 180 ? func_00382498(180, life) : life;
        pieces[i] = (s32)func_L01_003F79D8(parent, 2, *(s16 *)((u8 *)parent + 0xAA), i, (u8 *)parent + 0x10, (u8 *)parent + 0xF0,
                                        &velocity, x6, r, type, life, g, 0x80);
        if (pieces[i]) {
            count++;
        }
    } while (++i < 15);
    if (c) {
        callback = func_L01_0043B548(0x1CD7, 4);
        if (callback) {
            (*callback)(count, pieces, d, 7, 5, x0, -100000.0f);
        }
    }
    if (h) {
        func_L01_003D4C08(count, pieces, h, k, 30, one);
    }
}
/* localdecomp:end func_L01_00451FE0 */
