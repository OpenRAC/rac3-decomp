#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"
#include "structs/particle.h"

/* localdecomp:start func_L27_003FCBA0 */
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 base_size;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 rgba;
    /* 0x18 */ s32 end_rgba;
    /* 0x1C */ s32 unk_1C;
} JointSmokePuffSettings;
extern JointSmokePuffSettings joint_smoke_puff_settings_aquatos_base;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns two smoke puffs at one of the moby's joints, thrown along the joint's negative z axis
   with a random speed: a main one and a smaller one of a fixed color, with sizes and lifetime
   from the settings at `joint_smoke_puff_settings_aquatos_base`. */
void joint_smoke_puffs_spawn(struct Moby *moby, s32 joint) {
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    vu0_v4 pos;
    vu0_v4 velocity;
    JointSmokePuffSettings cfg;
    struct Particle *puff;
    vu0_v4 *pp;
    s32 base_size;
    s32 life;
    s32 size_growth;
    *(vu0_q *)&velocity = 0;
    velocity.z = -1.0f;
    cfg = joint_smoke_puff_settings_aquatos_base;
    moby_joint_matrix(moby, joint, joint_matrix);
    pos = ((struct FloranaEnemyProjectileVars *)joint_matrix)->position;
    vec4_transform(&velocity, &velocity, joint_matrix);
    vec_set_length(&velocity, &velocity, rand_range(cfg.unk_10, cfg.unk_0C));
    pp = &pos;
    life = cfg.unk_00 + rand_below(cfg.unk_02);
    base_size = (s32)cfg.base_size;
    size_growth = (s32)cfg.unk_04 + rand_below(2);
    puff = particle_spawn_smoke_puff(pp, &velocity, cfg.rgba, cfg.end_rgba, life, base_size, size_growth, 0);
    if (puff) puff->draw_range = 0x40;
    puff = particle_spawn_smoke_puff(pp, &velocity, 0x80002080, cfg.end_rgba, (s32)((f32)(cfg.unk_00 + rand_below(cfg.unk_02)) * 0.75f), (s32)cfg.base_size >> 1, (s32)cfg.unk_04 >> 1, 1);
    if (puff) puff->draw_range = 0x40;
}
/* localdecomp:end func_L27_003FCBA0 */
