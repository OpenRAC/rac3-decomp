#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_00473C80 */
typedef struct V_00473C80 { f32 x, y, z, w; } __attribute__((aligned(16))) V_00473C80;
typedef struct JointEffectData {
    void *owner;
    f32 size_start, size_end;
    s16 fade, life_start;
    f32 offset;
    u8 joint, alpha, pad16, axis;
} JointEffectData;
typedef struct JointEffectParticle {
    u8 type;
    s8 flags;
    u8 texture, render;
    u32 rgba;
    u8 spin, render2;
    s16 life;
    f32 size;
    V_00473C80 pos;
    JointEffectData data;
} JointEffectParticle;

extern JointEffectParticle *particle_alloc(s32);
extern s32 rand_below(s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern u8 *particle_texture_lists_l07[];

/* Spawns an effect particle attached to a joint of owner, optionally offset along one joint
   axis. size, color, opacity, lifetime and fade come from the arguments. Returns the particle,
   or 0. */
JointEffectParticle *joint_effect_spawn(void *owner, u8 joint, f32 size_start, f32 size_end, f32 offset, u32 rgba, u8 alpha, s16 life, s16 fade, u8 axis, s32 table, s32 index) {
    V_00473C80 matrix[4];
    V_00473C80 delta;
    JointEffectParticle *effect;
    JointEffectData *data;
    if (owner == 0) return 0;
    effect = particle_alloc(0x7A);
    if (effect != 0) {
        data = &effect->data;
        effect->flags = 0;
        effect->render2 = 0x44;
        effect->size = size_start;
        effect->render = 0x48;
        effect->spin = rand_below(0x100);
        effect->texture = particle_texture_lists_l07[table][index];
        effect->rgba = rgba;
        data->owner = owner;
        effect->life = life;
        data->joint = joint;
        data->size_start = size_start;
        data->size_end = size_end;
        data->life_start = life;
        data->fade = fade;
        data->axis = axis;
        data->alpha = alpha;
        data->offset = offset;
        if (offset != 0.0f) {
            moby_joint_matrix(data->owner, data->joint, matrix);
            vec_set_length(&delta, &matrix[data->axis], data->offset);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(effect->pos) : "m"(matrix[3]), "m"(delta) : "vf1", "vf2");
        } else {
            moby_point_position(data->owner, data->joint, &effect->pos);
        }
    }
    return effect;
}
/* localdecomp:end func_L07_00473C80 */
