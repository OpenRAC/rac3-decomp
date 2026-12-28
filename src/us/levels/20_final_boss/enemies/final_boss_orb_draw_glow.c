#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/final_boss_records.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003CE198 */
extern f32 final_boss_walk_accel_state17;
__asm__(".extern D_L20_001DEBD0, 4");
extern s32 orb_glow_color_a_us;
__asm__(".extern D_L20_001DEBC8, 4");
extern s32 orb_glow_color_b_us;
__asm__(".extern D_L20_001DEBCC, 4");
extern f32 orb_glow_pulse_rate_min_us;
__asm__(".extern D_L20_001DEBD4, 4");
extern f32 orb_glow_pulse_rate_max_us;
__asm__(".extern D_L20_001DEBD8, 4");
extern f32 orb_short_beam_width_us;
__asm__(".extern D_L20_001DEBDC, 4");
extern u32 orb_short_beam_color_a_us;
__asm__(".extern D_L20_001DEBE0, 4");
extern u32 orb_short_beam_color_b_us;
__asm__(".extern D_L20_001DEBE4, 4");
extern u8 D_L20_001E2E00_003CE198[];
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 rand_range_us(f32, f32);
extern void fx_billboard_us(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);

/*
 * Draw callback for the energy orb: draws three pulsing, spinning glows at the moby and twelve
 * short beams that swing round toward the camera, then scrolls the beam texture offset kept in the
 * pvars.
 */
void final_boss_orb_draw_glow_us(struct Moby *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 e[4] __attribute__((aligned(16)));
    f32 g[4] __attribute__((aligned(16)));
    struct FinalBossOrbRecord *p;
    s32 col;
    s32 i;
    f32 nb;
    f32 pf;
    p = a0->pvar;
    col = colour_lerp_us(orb_glow_color_a_us, orb_glow_color_b_us, fast_sin_us(final_boss_walk_accel_state17) * 0.5f + 0.5f);
    nb = angle_add_us(final_boss_walk_accel_state17, rand_range_us(orb_glow_pulse_rate_min_us, orb_glow_pulse_rate_max_us) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    pf = p->spin;
    final_boss_walk_accel_state17 = nb;
    fx_billboard_us(&a0->position, 0x43, col, 1, 2.25f, -0.1f, pf);
    fx_billboard_us(&a0->position, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -p->unk_04);
    fx_billboard_us(&a0->position, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -p->spin);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(d, D_L20_001E2E00_003CE198, &a0->position);
        vec_rotate_axis_us((u8 *)&p->unk_30[3104] + i * 0x10, (u8 *)&p->unk_30[3104] + i * 0x10, d, ((f32 *)(&p->unk_30[3296]))[i]);
        p->unk_2C = p->unk_2C + 0.03f;
        if (p->unk_2C > 2.5f) {
            p->unk_2C = 2.5f;
        }
        vec_set_length_us((u8 *)&p->unk_30[3104] + i * 0x10, (u8 *)&p->unk_30[3104] + i * 0x10, p->unk_2C);
        vec_add_ab(e, (u8 *)&p->unk_30[3104] + i * 0x10, &a0->position);
        *(vu0_q *)g = *(vu0_q *)&a0->position;
        fx_beam((vu0_q *)e, (vu0_q *)g, 0x12, 1, orb_short_beam_color_a_us, orb_short_beam_color_a_us, orb_short_beam_color_b_us, orb_short_beam_color_b_us, orb_short_beam_width_us, 3.0f, p->unk_D40);
    }
    p->unk_D40 = p->unk_D40 - rand_range_us(0.025f, 0.035f);
    if (p->unk_D40 <= -8.0f) {
        p->unk_D40 = p->unk_D40 + 8.0f;
    }
}
/* localdecomp:end func_L20_003CE198 */
