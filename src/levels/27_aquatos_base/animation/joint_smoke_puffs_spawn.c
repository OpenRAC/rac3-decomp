#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_003FCBA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_FCBA0;
typedef int u128_FCBA0 __attribute__((mode(TI)));
typedef struct { s16 h0; s16 h2; f32 f4; f32 f8; f32 fC; f32 f10; s32 f14; s32 f18; s32 f1C; } JointSmokePuffSettings;
extern JointSmokePuffSettings joint_smoke_puff_settings_aquatos_base;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns two smoke puffs at one of the moby's joints, thrown along the joint's negative z axis
   with a random speed: a main one and a smaller one of a fixed color, with sizes and lifetime
   from the settings at `joint_smoke_puff_settings_aquatos_base`. */
void joint_smoke_puffs_spawn(void *moby, s32 joint) {
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    V4_FCBA0 pos;
    V4_FCBA0 velocity;
    JointSmokePuffSettings cfg;
    u8 *puff;
    V4_FCBA0 *pp;
    s32 base_size;
    s32 life;
    s32 size_growth;
    *(u128_FCBA0 *)&velocity = 0;
    velocity.z = -1.0f;
    cfg = joint_smoke_puff_settings_aquatos_base;
    moby_joint_matrix(moby, joint, joint_matrix);
    pos = *(V4_FCBA0 *)(joint_matrix + 0x30);
    vec4_transform(&velocity, &velocity, joint_matrix);
    vec_set_length(&velocity, &velocity, rand_range(cfg.f10, cfg.fC));
    pp = &pos;
    life = cfg.h0 + rand_below(cfg.h2);
    base_size = (s32)cfg.f8;
    size_growth = (s32)cfg.f4 + rand_below(2);
    puff = particle_spawn_smoke_puff(pp, &velocity, cfg.f14, cfg.f18, life, base_size, size_growth, 0);
    if (puff) puff[9] = 0x40;
    puff = particle_spawn_smoke_puff(pp, &velocity, 0x80002080, cfg.f18, (s32)((f32)(cfg.h0 + rand_below(cfg.h2)) * 0.75f), (s32)cfg.f8 >> 1, (s32)cfg.f4 >> 1, 1);
    if (puff) puff[9] = 0x40;
}
/* localdecomp:end func_L27_003FCBA0 */
