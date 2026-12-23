#include "common.h"
#include "names/us/levels/level_07.h"

/* NTSC-U counterpart of func_L07_003B6E98 (src/levels/07_annihilation_nation/L07_003AF398.c) */
/* localdecomp:start func_L07_003B55A8 */
typedef struct JumpingBossBeamVecUs {
    f32 x, y, z, w;
} __attribute__((aligned(16))) JumpingBossBeamVecUs;
typedef struct JumpingBossMoby {
    u8 pad0[0x68];
    u8 *vars;
    u8 pad6C[0xF8 - 0x6C];
    f32 fF8;
} JumpingBossMoby;
typedef struct JumpingBossAimVars {
    u8 pad0[0x44];
    u8 b44;
    u8 pad45[0x80 - 0x45];
    JumpingBossBeamVecUs q80;
    u8 pad90[0x31A - 0x90];
    s16 h31A;
    u8 pad31C;
    u8 b31D;
} JumpingBossAimVars;
extern void func_003BDA38(void *, s32, void *);
extern f32 jumping_boss_lead_yaw(void *, void *);
extern f32 func_00389468(f32, f32);
extern f32 func_003BE6A8(f32, f32, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern s32 beam_shot_spawn(void *, void *, f32, f32, u8);
extern void joint_effect_spawn(void *, s32, u32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Aims a joint of the moby (joint arg1+2) at a point: reads the joint with moby_point_position,
 * computes a pitch angle, calls `beam_shot_spawn`, then emits four `joint_effect_spawn` effects at the
 * joint. */
void jumping_boss_fire_beam_us(JumpingBossMoby *obj, s32 arg1) {
    JumpingBossBeamVecUs a;
    JumpingBossBeamVecUs b;
    JumpingBossAimVars *vars = (JumpingBossAimVars *)obj->vars;
    s32 id = (u8)(arg1 + 2);
    f32 one;
    f32 ratio;
    f32 ang;
    f32 s;
    f32 t;

    func_003BDA38(obj, id, &a);
    one = 1.0f;
    ratio = func_00389468(jumping_boss_lead_yaw(obj, &vars->q80), obj->fF8) / 0.5235988f;
    if (ratio > one) {
        ratio = one;
    }
    s = -0.5f;
    t = func_003BE6A8(s, -2.0f, ratio);
    b = vars->q80;
    b.z = b.z + t;
    ang = func_00388A28(func_00388800(&a, &b), b.z - a.z);
    if (vars->h31A != 0) {
        ang = ang * ((f32)vars->h31A / 90.0f + one);
    }
    beam_shot_spawn(obj, &a, obj->fF8, -ang, vars->b44);
    if ((u8)(vars->b31D - 1) < 2) {
        s = 0.5f;
    }
    joint_effect_spawn(obj, id, 0xBF804020, 0, 8, 0, 1, 0x35, 0, 735000.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xBFA04020, 0, 8, 0, 1, 0x35, 0, 525000.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xC0FFFFFF, 0, 8, 0, 1, 0x35, 0, 367500.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xB0FFFFFF, 0, 8, 0, 1, 0x35, 0, 262500.0f, 21000.0f, s);
}
/* localdecomp:end func_L07_003B55A8 */
