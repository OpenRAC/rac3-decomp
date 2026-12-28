#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L24_003A6530 */
extern vu0_q D_L24_001E8F60_003A6530;
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 rand_angle_us(void);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x95C];
    /* 0x95C */ s32 unk_95C;
} ExhibitFighterBeamDrawData;


/* Draws a beam from joint 0 of the moby forward until it hits something (coll_line), with fx_beam,
 * billboards at both ends and a burst of glare particles scaled by a counter. */
void exhibit_fighter_beam_draw_us(struct Moby *a0) {
    u8 *p = a0->pvar;
    f32 v[4] __attribute__((aligned(16)));
    f32 r[4] __attribute__((aligned(16)));
    f32 m[16] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    u8 *q;
    f32 x;
    s32 i;

    moby_joint_matrix_us(a0, 0, m);
    *(vu0_q *)v = *(vu0_q *)m;
    vec_set_length_us(v, v, 0.1f);
    q = p + 0x970;
    vec_add_ab(v, v, &m[12]);
    vec_set_length_us(q, m, 10.0f);
    vec_add_ab(q, v, q);
    if (coll_line_us(v, q, 2, a0, 0) != 0) {
        *(vu0_q *)q = D_L24_001E8F60_003A6530;
    }
    *(vu0_q *)w = *(vu0_q *)q;
    fx_beam(v, w, 0xE, 0, 0x8010104F, 0x8010104F, 0x8010104F, 0x8010104F, (f32)((ExhibitFighterBeamDrawData *)p)->unk_95C * 0.1f, 1.0f, 0.0f);
    x = (f32)((ExhibitFighterBeamDrawData *)p)->unk_95C * 0.1f + (rand_range_us(0.0f, 0.1f) + 0.5f);
    fx_billboard_us(v, 0x31, 0x8010104F, 0, x, 0.08f, rand_angle_us());
    x = (f32)((ExhibitFighterBeamDrawData *)p)->unk_95C * 0.1f + (rand_range_us(0.0f, 0.2f) + 0.5f);
    fx_billboard_us(q, 0x31, 0x8010104F, 0, x, 0.08f, rand_angle_us());
    x = (f32)((ExhibitFighterBeamDrawData *)p)->unk_95C * 0.1f;
    for (i = 0; i < ((ExhibitFighterBeamDrawData *)p)->unk_95C + 1; i++) {
        qzero(r);
        r[0] = rand_range_us(-3.0f - x, x + 3.0f) * NTSC_FRAME_TIME;
        r[1] = rand_range_us(-3.0f - x, x + 3.0f) * NTSC_FRAME_TIME;
        r[2] = (rand_range_us(0.0f, 1.0f) + 2.0f) * NTSC_FRAME_TIME;
        particle_spawn_glare_us(p + 0x970, r, ((ExhibitFighterBeamDrawData *)p)->unk_95C * 2 + 15, DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME_SQUARED);
    }
}
/* localdecomp:end func_L24_003A6530 */
