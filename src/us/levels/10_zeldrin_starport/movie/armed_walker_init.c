#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "common.h"
extern s32 *level_splines_us[];
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
#include "vu0.h"
#include "structs/movie_types.h"
extern s32 armed_walker_init_us(struct Moby *);

/* localdecomp:start func_L10_003B69C8 */
extern void moby_point_position_us(void *, s32, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);


/* Initializes the armed enemy: fills in its movement, targeting and collision parameters, spawns
   the weapon moby (class 0x1611) as its child and picks the starting state, hiding both when it
   waits to be spawned. Returns 0. */
s32 armed_walker_init_us(struct Moby *m) {
    extern u8 *moby_spawn_us(s32, s32);
    extern void moby_follow_parent(void *, void *);
    extern void moby_sounds_stop(void *, s32);
    struct ArmedWalkerVars *p = m->pvar;
    s32 one = 1;

    p->unk_171 = 0x11;
    p->unk_180 = 0.100000009f;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.5f;
    p->unk_1CC = 6;
    p->unk_1CD = 0xC;
    p->unk_74 = 0.5f;
    p->unk_170 = 0x1C;
    p->unk_1A8 = 3;
    p->unk_334 = one;
    p->unk_338 = 0;
    p->unk_1D7 = 0;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    p->unk_198 = 0;
    p->unk_172 = 0x11;
    p->unk_17C = 0.533333361f;
    p->unk_184 = 0.00611111149f;
    p->unk_188 = 0.0102777779f;
    p->unk_18C = 0.0111111114f;
    p->unk_19C = 0.4f;
    p->unk_1CE = 6;
    p->unk_1CF = 0xC;
    p->unk_1DB = 0xFF;
    p->unk_70 = 0.7f;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = 0.7853982f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.00272222236f;
    walker_set_params(m, 0.00444444455f, 0.100000009f, 0.00698131742f, 0.209439531f);
    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 0xA;
        p->damage.health = 10.0f;
    }
    p->damage.unk_09 = one;
    p->damage.life_state = one;
    p->damage.aim_height = 2.0f;
    p->unk_2DC = moby_spawn_us(0x1611, 0x80);
    moby_follow_parent(&p->unk_2DC->bsphere, m);
    m->update_dist = p->unk_2DC->update_dist;
    m->draw_dist = p->unk_2DC->draw_dist;
    p->unk_2DC->mode_flags |= 0x100;
    moby_point_position_us(m, 0, &p->unk_2DC->position);
    p->unk_2DC->rotation.x = m->rotation.x;
    p->unk_2DC->rotation.y = m->rotation.y;
    p->unk_2DC->rotation.z = m->rotation.z;
    mat3_from_euler_vu0_us(p->unk_2DC->matrix, &p->unk_2DC->rotation);
    m->scale = m->pclass->scale * 1.5f;
    p->unk_2DC->scale = p->unk_2DC->pclass->scale * 1.5f;
    if (p->unk_2EC != 0) {
        *(vu0_v4 *)&p->unk_300 = *(vu0_v4 *)&m->position;
        p->rotation_z = m->rotation.z;
        moby_set_state(m, 0x1D, 4);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        p->unk_2DC->mode_flags |= 0x41;
        p->unk_2DC->mode_flags &= 0xEFFF;
        p->unk_2DC->collision = 0;
        moby_sounds_stop(&p->unk_2DC->bsphere, 1);
    } else if (p->unk_328 != 0) {
        if (p->level_spline_index != -1) {
            armed_walker_anim_blend(m, 0xD, 0, 0);
            *(vu0_v4 *)&m->position = ((LevelSplinesData *)level_splines_us[p->level_spline_index])->unk_10;
            moby_set_state(m, 1, 0);
            p->unk_338 = one;
        } else {
            armed_walker_anim_blend(m, 0xD, 0, 0);
            moby_set_state(m, 1, 0);
            p->unk_338 = one;
        }
    } else {
        moby_set_state(m, 1, 0);
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 0);
        }
        moby_anim_blend_us(&p->unk_2DC->bsphere, 0, 0, 0);
    }
    if (p->unk_33C != 0) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        p->unk_2DC->mode_flags |= 0x41;
        p->unk_2DC->mode_flags &= 0xEFFF;
        p->unk_2DC->collision = 0;
        moby_sounds_stop(&p->unk_2DC->bsphere, 1);
        moby_set_state(m, 0x1D, 4);
    }
    return 0;
}
/* localdecomp:end func_L10_003B69C8 */
