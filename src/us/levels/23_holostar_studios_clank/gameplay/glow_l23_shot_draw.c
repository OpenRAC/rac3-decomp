#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/hero.h"
extern s32 frame_counter_holostar;
#include "vu0.h"
extern void fx_billboard_us(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003BA1C0 */
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                              f32 e, f32 f, f32 g);
__asm__(".extern D_L23_001DE5D8, 4");
__asm__(".extern D_L23_001DE5DC, 4");
extern f32 glow_shot_beam_scale_us;
extern u32 glow_shot_beam_colour_us;

/* Draws a rotating energy glow at the moby with four fx_billboard layers at angles from a 60-frame
 * counter, plus a long fx_beam along its direction vector. */
void glow_l23_shot_draw_us(struct Moby *m)
{
    vu0_q a;
    vu0_q b;
    u8 *v;
    f32 ang;

    ang = (f32)(frame_counter_holostar % 60) / 60.0f * 6.2831855f - 1.5707964f;
    v = m->pvar;
    fx_billboard_us(&m->position, 0x67, 0x40003080, 1, m->scale, 0.0f, ang);
    fx_billboard_us(&m->position, 0x67, 0x40005080, 1, m->scale * 1.2f, 0.0f, -ang);
    fx_billboard_us(&m->position, 0x68, 0x80002080, 1, m->scale * 0.4f, 0.0f, ang);
    fx_billboard_us(&m->position, 7, 0x40008080, 1, m->scale * 0.4f, 0.0f, ang);
    vec_set_length_us(&a, v + 0x40, m->scale);
    vec_add_ba(&a, &m->position, &a);
    vec_set_length_us(&b, v + 0x40, m->scale * -4.0f * glow_shot_beam_scale_us);
    vec_add_ba(&b, &m->position, &b);
    fx_beam(&b, &a, 0x69, 1, glow_shot_beam_colour_us, glow_shot_beam_colour_us, glow_shot_beam_colour_us, glow_shot_beam_colour_us,
                      m->scale * glow_shot_beam_scale_us, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003BA1C0 */
