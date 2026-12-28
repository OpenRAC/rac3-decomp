#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/enemies_types.h"

extern s32 enemy_pair_init_us(void *);

/* localdecomp:start func_L20_003F8C80 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void enemy_pair_anim_blend(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* First-update setup: fills the pvars with movement, health and attack settings, spawns the
   partner moby (class 0x1E00), doubles both scales and sets the starting state and animation.
   Always returns 0. */
s32 enemy_pair_init_us(void *arg)
{
    EnemyPairMoby *m = arg;
    EnemyPairPvars *p = (EnemyPairPvars *)m->pvars;
    u8 one;

    p->unk_190 = 0.5f;
    p->unk_170 = 6;
    p->unk_1A8 = 3;
    p->unk_19C = 0.15f;
    one = 1;
    p->unk_1DB = 0xFF;
    p->unk_194 = 0.5f;
    p->unk_70 = 0.7f;
    p->unk_74 = 0.5f;
    p->unk_78 = 0.75f;
    p->unk_7C = 1.0f;
    p->unk_80 = DEG_TO_RAD(85.0f);
    p->unk_A0 = DEG_TO_RAD(20.0f);
    p->unk_9C = 0.0027222223579883575f;
    p->unk_1D7 = one;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    if (m->uid != 0x25) {
        p->unk_AC = p->unk_310;
    }
    walker_set_params(m, 0.003888888983055949f, 0.0833333358168602f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 100;
        p->unk_30 = 100.0f;
    }
    p->unk_39 = one;
    p->unk_3E = one;
    p->unk_40 = 2.0f;
    p->child = (EnemyPairMoby *)moby_spawn_us(0x1E00, 0x80);
    if (p->child) {
        p->child2 = p->child;
    }
    moby_follow_parent((u8 *)p->child, (u8 *)m);
    m->draw_dist = 0xFF;
    m->scale = m->pclass->unk_24 + m->pclass->unk_24;
    p->child->scale = p->child->pclass->unk_24 + p->child->pclass->unk_24;
    moby_set_state(m, 1, 0);
    enemy_pair_anim_blend(m, 0, 0, 0);
    if (p->unk_2F8) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    return 0;
}
/* localdecomp:end func_L20_003F8C80 */
