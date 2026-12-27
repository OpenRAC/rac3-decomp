#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/hero.h"
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003AF3D8 */
extern s32 D_L23_001DECC0_3B0CE0;
__asm__(".extern D_L23_001DECC0_3B0CE0, 4");
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                          f32 f0, f32 f1, f32 f2);
extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
extern void particle_spawn_three_phase_us(void *, void *, void *, u32, u32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} HolostarProjectileDrawData;


/* Draw callback for the projectile: a beam trailing back along its velocity and a glow at its
   position. Homing shots have a longer trail and alternate between two particle effects. */
void holostar_projectile_draw_us(struct Moby *o)
{
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 *pp = &pos;
    vu0_v4 *pd = &dir;
    vu0_v4 a;
    vu0_v4 b;
    u8 *v;
    vu0_v4 *t;
    f32 s;

    *pp = o->position;
    v = o->pvar;
    t = (vu0_v4 *)(v + 0x10);
    s = 0.1f;
    if (((HolostarProjectileDrawData *)v)->unk_0C != 0)
        s = 0.5f;
    vec_set_length_us(pd, t, s);
    vec_sub_ab(pd, pp, pd);
    fx_beam((vu0_q *)pp, (vu0_q *)pd, 0x16, 0, 0x60606080, 0x60606080, 0x60606080, 0x60606080, 0.05f, 1.0f, 0.0f);
    fx_billboard_us(pd, 6, 0x80002080, 1, 0.2f, 0.0f, 0.0f);
    if (((HolostarProjectileDrawData *)v)->unk_0C != 0) {
        if (D_L23_001DECC0_3B0CE0 & 1) {
            vec_scale_us(&a, t, 0.5f);
            particle_spawn_three_phase_us(pd, &a, &a, 0xFF008080, 0xFF404080, 5, 5, 5, -1);
        } else {
            qzero(&b);
            qzero(&a);
            a.w = 0.4f;
            b.z = 0.01f;
            b.w = 0.8f;
            particle_spawn_three_phase_us(pd, &a, &b, 0x60406060, 0x60808080, 5, 0x14, 0x14, -1);
        }
    }
}
/* localdecomp:end func_L23_003AF3D8 */
