#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003B6F98 (src/levels/shared/L03_003B68D8.c). */
#include "common.h"

/* localdecomp:start func_L03_003B5390 */
typedef struct { u8 p0[0x34]; f32 f34; f32 f38; f32 f3C; } RingBlockerDrawVarsUs;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; RingBlockerDrawVarsUs *st; u8 p6C[0x96 - 0x6C]; u16 h96; } RingBlockerDrawMobyUs;
extern f32 func_003BEBF8(void *, f32, f32);
extern f32 func_00389380(f32, f32);
extern void moby_draw_quad(u8 *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_L03_001DEAAC, 4");
extern f32 ring_blocker_pulse_step_us;
__asm__(".extern D_L03_001DEAA4_003B5390, 4");
extern f32 D_L03_001DEAA4_003B5390;
__asm__(".extern D_L03_001DEAA8_003B5390, 4");
extern f32 D_L03_001DEAA8_003B5390;
__asm__(".extern D_L03_001DEAB4_003B5390, 4");
extern u32 D_L03_001DEAB4_003B5390;
__asm__(".extern D_L03_001DEAB8_003B5390, 4");
extern u32 D_L03_001DEAB8_003B5390;
__asm__(".extern D_L03_001DEABC, 4");
extern s32 ring_blocker_first_texture_us;
__asm__(".extern D_L03_001DEAC0_003B5390, 4");
extern s32 D_L03_001DEAC0_003B5390;
__asm__(".extern D_L03_001DEAC4_003B5390, 4");
extern f32 D_L03_001DEAC4_003B5390;

void ring_blocker_draw_us(void *self) {
    RingBlockerDrawMobyUs *o = (RingBlockerDrawMobyUs *)self;
    RingBlockerDrawVarsUs *st;
    f32 ang;
    u32 a;
    u32 b;
    s32 al;
    u32 r;
    u32 g;
    u32 bl;

    st = o->st;
    if (func_003BEBF8(&st->f38, st->f3C, ring_blocker_pulse_step_us) == 0.0f) {
        if (st->f3C == D_L03_001DEAA4_003B5390) {
            st->f3C = D_L03_001DEAA8_003B5390;
        } else {
            st->f3C = D_L03_001DEAA4_003B5390;
        }
    }
    ang = func_00389380(0.0f, st->f34 * 0.017453292f);
    if (o->b20 == 6) {
        a = D_L03_001DEAB4_003B5390;
        b = D_L03_001DEAB8_003B5390;
        r = a & 0xFF;
        g = (a >> 8) & 0xFF;
        bl = (a >> 16) & 0xFF;
        al = a >> 24;
        al -= o->h96 * 4;
        if (al < 0) {
            al = 0;
        }
        a = (al << 24) | (bl << 16) | (g << 8) | r;
        r = b & 0xFF;
        g = (b >> 8) & 0xFF;
        bl = (b >> 16) & 0xFF;
        al = b >> 24;
        al -= o->h96 * 4;
        if (al < 0) {
            al = 0;
        }
        b = (al << 24) | (bl << 16) | (g << 8) | r;
        moby_draw_quad((u8 *)o, D_L03_001DEAC0_003B5390, b, 1, st->f38, D_L03_001DEAC4_003B5390, -ang);
        moby_draw_quad((u8 *)o, ring_blocker_first_texture_us, a, 1, st->f38, D_L03_001DEAC4_003B5390, ang);
    } else {
        moby_draw_quad((u8 *)o, D_L03_001DEAC0_003B5390, D_L03_001DEAB8_003B5390, 1, st->f38, D_L03_001DEAC4_003B5390, -ang);
        moby_draw_quad((u8 *)o, ring_blocker_first_texture_us, D_L03_001DEAB4_003B5390, 1, st->f38, D_L03_001DEAC4_003B5390, ang);
    }
    st->f34 = st->f34 + 1.0f;
    if (st->f34 > 359.0f) {
        st->f34 = 0.0f;
    } else if (st->f34 < 0.0f) {
        st->f34 = 359.0f;
    }
}
/* localdecomp:end func_L03_003B5390 */
