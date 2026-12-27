#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"
/* localdecomp:end func_L07_003B48E8 */

/* localdecomp:start func_L07_003B3088 */
extern struct ParticleTextureLists particle_texture_lists_l07_us;
/* Emits two flame particles from the end of arm side (joint side*3+8), shooting out along the
   joint's axis (reversed for side 1). */
void wheeled_boss_arm_muzzle_flames_us(void *obj, u8 side) {
    extern void moby_joint_matrix_us(void *, s32, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_jitter_us(void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
    struct { vu0_q matrix[4]; vu0_q position, direction, jitter, velocity; } v;
    s32 i;
    s32 life;
    f32 a,b;
    struct Particle *p;
    moby_joint_matrix_us(obj, side * 3 + 8, v.matrix);
    v.direction = v.matrix[0];
    if (side == 1) vec_neg(&v.direction, &v.direction);
    vec_scale_us(&v.position, &v.direction, 1.0f);
    vec_add_ab(&v.position, &v.matrix[3], &v.position);
    i=1;
    do {
        v.jitter = v.position;
        vec_jitter_us(&v.jitter, 1.0f);
        vec_scale_us(&v.velocity, &v.direction, rand_range_us(0.0833333358f, 0.416666687f));
        vec_jitter_us(&v.velocity, 0.0500000045f);
        life = rand_int_us(20,30);
        a = rand_range_us(52500.0f,105000.0f);
        b = rand_range_us(315000.0f,525000.0f);
        p = particle_spawn_flame(&v.position,&v.velocity,life,0x808080,rand_below_us(2) ? 3 : -3,127,0,0,a,b,0.0f);
        if (p) p->texture = *particle_texture_lists_l07_us.unk_16C;
        --i;
    } while (i >= 0);
}
/* localdecomp:end func_L07_003B3088 */
