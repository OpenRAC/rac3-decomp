#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `moby_break_explode`. Constants changed from PAL to NTSC-U: 75 -> 90; 0.05 ->
 * 0.0416667.
 */
/* localdecomp:start func_L20_003FF208 */
#include "vu0.h"


extern u8 D_L20_001D66B0_003FF208[8];
__asm__(".extern D_L20_001D66B0_003FF208, 16");
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_spawn_copy(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void func_L02_00426140_003FF208(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90_003FF208(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Breaks a moby: plays sound 0 and throws the pieces chosen by piece_mask, then at a point offset
   along one of its axes and above it spawns glints, sprays particles and sets off an explosion,
   drops bolts and removes it. Offsets and blast size scale with the moby's scale. */
void moby_break_explode_us(struct Moby *q, s32 a, s32 i, s32 b, s32 c, f32 x, f32 y, f32 z) {
    struct Moby *p = q;
    s16 k = i;
    vu0_v4 tmp;
    vu0_v4 v;
    vu0_v4 *pt;

    moby_play_sound_us(0, 0, p);
    crate_debris_spawn_us(p, a, D_L20_001D66B0_003FF208, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (b != 0) {
        moby_spawn_copy(p, b);
    }
    pt = &tmp;
    tmp = p->position;
    v = ((vu0_v4 *)q)[k + 12];
    vec_set_length_us(&v, &v, p->scale / ((ExplodingBreakableClass *)p->pclass)->unk_24 * x);
    tmp.z += p->scale / ((ExplodingBreakableClass *)p->pclass)->unk_24 * y;
    vec_add_ab(&tmp, &tmp, &v);
    func_L02_00426140_003FF208(p, pt, 20, 0, D_L20_001D66B0_003FF208, c, 0, 90, 0.5f, 20.0f, 0.3f, 0.6f);
    moby_particle_spray_us(p, pt, 1.0f, D_L20_001D66B0_003FF208, 15, 0, 0.0416666679f, 2.5f, 5.0f, 1.0f, 1);
    func_L01_0032FE90_003FF208((u8 *)pt, 0, 0, 0, 0, 2, 5, 0, p->scale / ((ExplodingBreakableClass *)p->pclass)->unk_24 * z, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(p, 1, 0.0f);
    moby_remove_us(p);
}
/* localdecomp:end func_L20_003FF208 */
