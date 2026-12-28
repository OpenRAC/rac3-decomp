#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003B5390 */
extern f32 approach_float_us(void *, f32, f32);
extern f32 angle_add_us(f32, f32);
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

/* Draw callback of a ring blocker: two counter-rolling quads whose size pulses, fading out while
   the blocker sinks (state 6). */
void ring_blocker_draw_us(struct Moby *self) {
    struct Moby *o = self;
    RingBlockerDrawVarsUs *st;
    f32 ang;
    u32 a;
    u32 b;
    s32 al;
    u32 r;
    u32 g;
    u32 bl;

    st = o->pvar;
    if (approach_float_us(&st->size, st->target, ring_blocker_pulse_step_us) == 0.0f) {
        if (st->target == D_L03_001DEAA4_003B5390) {
            st->target = D_L03_001DEAA8_003B5390;
        } else {
            st->target = D_L03_001DEAA4_003B5390;
        }
    }
    ang = angle_add_us(0.0f, st->unk_34 * DEG_TO_RAD(1.0f));
    if (o->state == 6) {
        a = D_L03_001DEAB4_003B5390;
        b = D_L03_001DEAB8_003B5390;
        r = a & 0xFF;
        g = (a >> 8) & 0xFF;
        bl = (a >> 16) & 0xFF;
        al = a >> 24;
        al -= o->state_time * 4;
        if (al < 0) {
            al = 0;
        }
        a = (al << 24) | (bl << 16) | (g << 8) | r;
        r = b & 0xFF;
        g = (b >> 8) & 0xFF;
        bl = (b >> 16) & 0xFF;
        al = b >> 24;
        al -= o->state_time * 4;
        if (al < 0) {
            al = 0;
        }
        b = (al << 24) | (bl << 16) | (g << 8) | r;
        moby_draw_quad((u8 *)o, D_L03_001DEAC0_003B5390, b, 1, st->size, D_L03_001DEAC4_003B5390, -ang);
        moby_draw_quad((u8 *)o, ring_blocker_first_texture_us, a, 1, st->size, D_L03_001DEAC4_003B5390, ang);
    } else {
        moby_draw_quad((u8 *)o, D_L03_001DEAC0_003B5390, D_L03_001DEAB8_003B5390, 1, st->size, D_L03_001DEAC4_003B5390, -ang);
        moby_draw_quad((u8 *)o, ring_blocker_first_texture_us, D_L03_001DEAB4_003B5390, 1, st->size, D_L03_001DEAC4_003B5390, ang);
    }
    st->unk_34 = st->unk_34 + 1.0f;
    if (st->unk_34 > 359.0f) {
        st->unk_34 = 0.0f;
    } else if (st->unk_34 < 0.0f) {
        st->unk_34 = 359.0f;
    }
}
/* localdecomp:end func_L03_003B5390 */
