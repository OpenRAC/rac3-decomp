#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `megabot_spawn_mortar_shell` in
 * src/levels/shared/gameplay/megabot_walk_update.c: +0x1C takes the count as it is (no 50 Hz
 * rescale), so the 1.0f store is the last one (it must be the last use of v for sched1), the $gp
 * data 0x40 later.
 */
/* localdecomp:start func_L06_00357C38 */
extern u8 *moby_spawn_us(s32 a, s32 b);
extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 vec_length_xy_us(f32 *v);
extern void mat3_from_euler_vu0_us(u8 *a, u8 *b);
extern s32 megabot_shot_lifetime_us;
__asm__(".extern D_L06_001DD398, 4");
extern f32 megabot_shot_start_scale_us;
__asm__(".extern D_L06_001DD39C, 4");
extern s32 megabot_shot_shrink_delay_us;
__asm__(".extern D_L06_001DD3AC, 4");

/* Spawns a Megabot gun shot (class 0x1738) owned by a0 at a1 with velocity a2, turned to face its
   flight; a3 selects its texture, f12 its roll and f13 its damage. Returns the moby or 0. */
struct Moby *megabot_spawn_shot_us(struct Moby *a0, f32 *a1, f32 *a2, s32 a3, f32 f12, f32 f13) {
    struct Moby *m = (struct Moby *)moby_spawn_us(0x1738, 0x80);
    struct MegabotSpawnShotVars *v;
    s32 n, k;
    f32 g;

    if (m != 0) {
        m->update_dist = 0xFF;
        m->state = 0;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        v = m->pvar;
        m->light = a0->light;
        *(vu0_q *)&m->position = *(vu0_q *)a1;
        *(vu0_q *)&v->unk_00 = *(vu0_q *)a2;
        n = megabot_shot_lifetime_us;
        k = megabot_shot_shrink_delay_us;
        g = megabot_shot_start_scale_us;
        v->unk_1C = n;
        v->size = k;
        v->owner = a0;
        v->texture = a3;
        v->damage = f13;
        v->start_scale = g;
        v->unk_2C = 1.0f;
        m->rotation.x = f12;
        m->rotation.z = fast_atan2_us(a2[0], a2[1]);
        m->rotation.y = -fast_atan2_us(vec_length_xy_us(a2), a2[2]);
        mat3_from_euler_vu0_us((u8 *)m->matrix, (u8 *)&m->rotation);
    }
    return m;
}
/* localdecomp:end func_L06_00357C38 */
