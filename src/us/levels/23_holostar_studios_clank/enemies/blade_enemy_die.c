#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `blade_enemy_die` in
 * src/levels/23_holostar_studios_clank/enemies/blade_enemy_update.c. Constants changed from PAL to
 * NTSC-U: 200 -> 240.
 */
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L23_003AE510 */
extern f32 blade_enemy_knockback_step_us;
__asm__(".extern D_L23_001DE264, 4");
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed_us(void *, s32, s32);

/* Sets up an object: computes a direction vector from an angle and a clamped length, calls
 * `moby_debris_throw` with it, sets some fields to 240 and 0, calls moby_killed when a flag is 0, and
 * spawns an effect at its position. */
void blade_enemy_die_us(struct Moby *o)
{
    struct BladeEnemyRecord *v = o->pvar;
    f32 d[4];
#ifdef VERSION_KR
    f32 part;
    f32 reach;
    f32 part_y;
    f32 reach_y;
#endif

#ifdef VERSION_KR
    part = fast_cos_us(v->angle);
    part *= 0.5f;
    reach = v->unk_2B8;
    reach = blade_enemy_knockback_step_us < reach ? blade_enemy_knockback_step_us : reach;
    d[0] = part * reach;
    part_y = fast_sin_us(v->angle);
    part_y *= 0.5f;
    reach_y = v->unk_2B8;
    reach_y = blade_enemy_knockback_step_us < reach_y ? blade_enemy_knockback_step_us : reach_y;
    d[1] = part_y * reach_y;
#else
    d[0] = fast_cos_us(v->angle) *
           (blade_enemy_knockback_step_us < v->unk_2B8 ? blade_enemy_knockback_step_us * 0.5f : v->unk_2B8 * 0.5f);
    d[1] = fast_sin_us(v->angle) *
           (blade_enemy_knockback_step_us < v->unk_2B8 ? blade_enemy_knockback_step_us * 0.5f : v->unk_2B8 * 0.5f);
#endif
    d[2] = 0.0f;
    moby_play_sound_us(0, 0, o);
    moby_debris_throw((s32)o, 0x3FF, (u8 *)d, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 1.0f);
    v->unk_210 = 240;
    v->unk_228 = 0;
    v->unk_244 = 0;
    if (v->unk_2B0 == 0)
        moby_killed_us(o, 0, 3);
    explosion_spawn_us(&o->position, 1, 10, 20, 0, 4, 20, 2, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L23_003AE510 */
