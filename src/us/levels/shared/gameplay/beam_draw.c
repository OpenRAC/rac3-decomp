#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003B1EF0 */
#include "vu0.h"

extern f32 beam_scroll_speed_holostar_us;
__asm__(".extern D_L13_001DE8F4, 4");
extern f32 D_L13_001DE8F8;
__asm__(".extern D_L13_001DE8F8, 4");
extern f32 D_L13_001DE8FC;
__asm__(".extern D_L13_001DE8FC, 4");
extern f32 D_L13_001DE900;
__asm__(".extern D_L13_001DE900, 4");
extern s32 beam_texture_holostar_us;
__asm__(".extern D_L13_001DE904, 4");
extern u32 beam_color_holostar_us;
__asm__(".extern D_L13_001DE908, 4");
extern void moby_gravity_up(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Draw callback for the beam: scrolls its texture and draws a camera-facing quad from the beam's
   start to its end, 1.5 times wider at the end. */
void beam_draw_us(struct Moby *a0) {
    vu0_v4 m0, m1, m2, m3, m4, m5, m6;
    f32 t;
    struct BeamRecord *v;

    v = a0->pvar;
    moby_gravity_up(a0, &m0, 1);
    m2 = v->unk_00;
    vec_set_length_us(&m0, &m0, 1.0f);
    vec_set_length_us(&m2, &m2, -1.0f);
    vec3_cross_us(&m1, &m0, &m2);
    vec_set_length_us(&m1, &m1, 1.0f);
    m3 = v->unk_10;
    vec_scale_us(&m0, &m0, D_L13_001DE8F8 * v->unk_2C);
    vec_scale_us(&m1, &m1, D_L13_001DE900 * v->unk_2C);
    vec_scale_us(&m2, &m2, D_L13_001DE8FC);
    vec_scale_us(&m4, &m2, -1.0f);
    vec_add_ab(&m3, &m3, &m4);
    t = v->scroll + beam_scroll_speed_holostar_us;
    v->scroll = t;
    if (1.0f < t) {
        v->scroll = t - 1.0f;
    }
    vec_set_length_us(&m5, v, v->unk_30);
    vec_add_ab(&m5, &v->unk_10, &m5);
    m6 = v->unk_10;
    fx_beam(&m6, &m5, beam_texture_holostar_us, 0, beam_color_holostar_us, beam_color_holostar_us, beam_color_holostar_us, beam_color_holostar_us,
                      v->unk_2C, v->unk_2C * 1.5f, v->scroll);
}
/* localdecomp:end func_L13_003B1EF0 */
