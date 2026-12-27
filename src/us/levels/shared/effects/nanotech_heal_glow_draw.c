#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0039C798 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C798;
extern f32 nanotech_glow_spin_steps_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE218, 4");
extern f32 nanotech_glow_ring_sizes_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE228, 4");
extern f32 nanotech_glow_ring_heights_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE238, 4");
extern s32 nanotech_glow_color_from_us, nanotech_glow_color_to_us;
extern s32 nanotech_glow_color_from_alt_us, nanotech_glow_color_to_alt_us;
extern s32 D_L01_001DE20C, D_L01_001DE210;
extern s32 nanotech_pickup_glow_frames_us;
extern u8 *D_L01_00221118_0039C798[];
__asm__(".extern D_L01_001DE1FC, 4");
__asm__(".extern D_L01_001DE200, 4");
__asm__(".extern D_L01_001DE204, 4");
__asm__(".extern D_L01_001DE208, 4");
__asm__(".extern D_L01_001DE20C, 4");
__asm__(".extern D_L01_001DE210, 4");
__asm__(".extern D_L01_001DE1AC, 4");

/* Draws up to four stacked, spinning glow particles in front of the moby, one per running timer
   in its pvars, changing color and fading as each timer runs. Returns 1 while any of them still
   has 49 or more frames left. */
s32 nanotech_heal_glow_draw_us(struct Moby *obj) {
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 timer_tick_short_us(void *);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern struct Particle *particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    Vec4 va;
    Vec4 vb;
    s32 found;
    NanotechGlowVars *st;
    s32 i;
    s32 x;
    s32 col;
    s32 al;
    s32 ah;
    f32 f1;
    f32 z;
    f32 d;
    f32 t;
    f32 keep;
    struct Particle *r;

    st = obj->pvar;
    vec_sub_ab(&va, &D_L01_001E2A40_0039C798, &obj->position);
    vec_set_length_us(&va, &va, -0.3f);
    found = 0;
    vec_set_length_us(&vb, &va, 0.1f);
    vec_add_ba(&va, &va, &obj->position);
    z = va.v[2];
    for (i = 0; i < 4; i++) {
        if (timer_tick_short_us(&st->time[i]) != 0) {
            continue;
        }
        f1 = st->angle[i] + nanotech_glow_spin_steps_us[i];
        if (st->time[i] >= 0x31) {
            found = 1;
        }
        st->angle[i] = f1;
        if (255.0f <= f1) {
            st->angle[i] = f1 - 255.0f;
        } else if (f1 <= 0.0f) {
            st->angle[i] = f1 + 255.0f;
        }
        keep = fabs_asm(0.5f - (f32)(0xFF - st->time[i]) / 255.0f);
        if (st->flag != 0) {
            col = colour_lerp_us(nanotech_glow_color_from_alt_us, nanotech_glow_color_to_alt_us, keep);
        } else {
            col = colour_lerp_us(nanotech_glow_color_from_us, nanotech_glow_color_to_us, keep);
        }
        x = D_L01_001DE210;
        d = 1.0f - (f32)st->time[i] / (f32)nanotech_pickup_glow_frames_us;
        al = col >> 24;
        va.v[2] = z + nanotech_glow_ring_heights_us[i];
        t = 1.0f - d;
        al = (s32)((f32)al * t);
        ah = al << 24;
        r = particle_spawn_still_us(&va, ah | (col & 0xFFFFFF),
                              (u8)(s32)st->angle[i], x, 0, 2, 1, 0,
                              nanotech_glow_ring_sizes_us[i] * d);
        if (r != 0) {
            r->texture = *D_L01_00221118_0039C798[0xF8 / 4];
        }
        r = particle_spawn_still_us(&va, ah | 0xFFFFFF,
                              (u8)(s32)st->angle[i], D_L01_001DE210, D_L01_001DE20C, 2, 1, 0,
                              nanotech_glow_ring_sizes_us[i] * (d * 0.7f));
        if (r != 0) {
            r->texture = *D_L01_00221118_0039C798[0xF8 / 4];
        }
        vec_add_ab(&va, &va, &vb);
    }
    return found;
}
/* localdecomp:end func_L01_0039C798 */
