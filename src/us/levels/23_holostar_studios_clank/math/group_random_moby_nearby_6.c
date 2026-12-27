#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `enemy_1be3_die` in
 * src/levels/23_holostar_studios_clank/math/group_random_moby_nearby.c. Constants changed from PAL
 * to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L23_003B5188 */
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed_us(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/* Death effect for a moby: fires `moby_debris_throw` with a velocity from its heading, calls
 * moby_killed, plays a sound, spawns an explosion effect with `explosion_spawn_us` slightly above it,
 * then removes it. */
void enemy_1be3_die_us(struct Moby *m)
{
    struct Enemy1be3DieRecord *v = m->pvar;
    Vec4 d;
    Vec4 p;

    d.v[0] = fast_cos_us(v->angle) * (v->unk_2FC * 0.0166666675f);
    d.v[1] = fast_sin_us(v->angle) * (v->unk_2FC * 0.0166666675f);
    d.v[2] = 0.0f;
    moby_debris_throw((s32)m, 0x3FF, (u8 *)&d, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0.05f);
    moby_killed_us(m, 0, 3);
    moby_play_sound_us(3, 0, m);
    p = *(Vec4 *)&m->position;
    p.v[2] += 0.2f;
    explosion_spawn_us((u8 *)&p, 1, 10, 20, 0, 4, 20, 2, 0.2f, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_remove_us(m);
}
/* localdecomp:end func_L23_003B5188 */
