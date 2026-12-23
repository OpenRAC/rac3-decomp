#include "common.h"

/* localdecomp:start func_L07_00473C80 */
typedef struct V_00473C80 { f32 x, y, z, w; } __attribute__((aligned(16))) V_00473C80;
typedef struct Payload_00473C80 {
    void *owner;
    f32 size_start, size_end;
    s16 fade, life_start;
    f32 offset;
    u8 joint, alpha, pad16, axis;
} Payload_00473C80;
typedef struct Effect_00473C80 {
    u8 type;
    s8 flags;
    u8 texture, render;
    u32 rgba;
    u8 spin, render2;
    s16 life;
    f32 size;
    V_00473C80 pos;
    Payload_00473C80 data;
} Effect_00473C80;

extern Effect_00473C80 *func_L01_004618E0(s32);
extern s32 func_00382468(s32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern u8 *D_L07_0021EC98[];

/* Spawns an effect particle attached to a joint of owner, optionally offset along one joint
   axis. size, color, opacity, lifetime and fade come from the arguments. Returns the particle,
   or 0. */
Effect_00473C80 *func_L07_00473C80(void *owner, u8 joint, f32 size_start, f32 size_end, f32 offset, u32 rgba, u8 alpha, s16 life, s16 fade, u8 axis, s32 table, s32 index) {
    V_00473C80 matrix[4];
    V_00473C80 delta;
    Effect_00473C80 *effect;
    Payload_00473C80 *data;
    if (owner == 0) return 0;
    effect = func_L01_004618E0(0x7A);
    if (effect != 0) {
        data = &effect->data;
        effect->flags = 0;
        effect->render2 = 0x44;
        effect->size = size_start;
        effect->render = 0x48;
        effect->spin = func_00382468(0x100);
        effect->texture = D_L07_0021EC98[table][index];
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
            func_003C2EC0(data->owner, data->joint, matrix);
            func_0038CF68(&delta, &matrix[data->axis], data->offset);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(effect->pos) : "m"(matrix[3]), "m"(delta) : "vf1", "vf2");
        } else {
            func_003C2F58(data->owner, data->joint, &effect->pos);
        }
    }
    return effect;
}
/* localdecomp:end func_L07_00473C80 */
