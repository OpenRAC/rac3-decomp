#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"

/* types of `boss_beam_spawn`, from upstream's L20_003E5058.c */

/* localdecomp:start func_L20_003E56D8 */
extern u8 final_boss_zero_vector[8];
__asm__(".extern D_L20_001D66B0, 16");
extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);

/* Spawns a boss beam (class 0x1CC1) for `owner` at `start` pointing along `dir`, carrying the
   given damage and damage flags and living for 17 frames, with a sparkle at its start. Returns
   the moby, or 0 if none was free. */
struct Moby *boss_beam_spawn(u8 *owner, u8 *start, struct FloranaEnemyProjectileVars *dir, u8 damage, s32 damage_flags) {
    struct Moby *moby;
    struct BossBeamL20Vars *pvars;
    u8 *start_copy;
    vu0_q start_quad;

    moby = moby_spawn(0x1CC1, 0x40);
    if (moby != 0) {
        moby->parent = owner;
        moby->in_view = 1;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        pvars = moby->pvar;
        start_quad = *(vu0_q *)start;
        start_copy = pvars->start_copy;
        *(vu0_q *)&moby->position = start_quad;
        *(vu0_q *)start_copy = start_quad;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)dir;
        moby->rotation.z = fast_atan2(*(f32 *)dir, dir->from.y);
        moby->rotation.y = -fast_atan2(vec_length_xy(dir), dir->from.z);
        pvars->unk_2C = 0.5f;
        pvars->damage = damage;
        pvars->damage_flags = damage_flags;
        pvars->unk_25 = 17;
        pvars->unk_34 = 0;
        pvars->unk_30 = 0;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 1, -1);
        particle_spawn_sparkle(start_copy, 8, 0x3F00005F, 0, 2, final_boss_zero_vector, 0, 2.0f, 3.0f, 0.0f);
    }
    return moby;
}
/* localdecomp:end func_L20_003E56D8 */
