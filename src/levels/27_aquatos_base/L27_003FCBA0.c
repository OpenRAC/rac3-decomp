#include "common.h"

/* localdecomp:start func_L27_003FCBA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_FCBA0;
typedef int u128_FCBA0 __attribute__((mode(TI)));
typedef struct { s16 h0; s16 h2; f32 f4; f32 f8; f32 fC; f32 f10; s32 f14; s32 f18; s32 f1C; } S_FCBA0;
extern S_FCBA0 D_L27_001D6C20;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns two smoke puffs at one of the moby's joints, thrown along the joint's negative z axis
   with a random speed: a main one and a smaller one of a fixed color, with sizes and lifetime
   from the settings at D_L27_001D6C20. */
void func_L27_003FCBA0(void *moby, s32 joint) {
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    V4_FCBA0 pos;
    V4_FCBA0 velocity;
    S_FCBA0 cfg;
    u8 *puff;
    V4_FCBA0 *pp;
    s32 base_size;
    s32 life;
    s32 size_growth;
    *(u128_FCBA0 *)&velocity = 0;
    velocity.z = -1.0f;
    cfg = D_L27_001D6C20;
    func_003C2EC0(moby, joint, joint_matrix);
    pos = *(V4_FCBA0 *)(joint_matrix + 0x30);
    func_0038D028(&velocity, &velocity, joint_matrix);
    func_0038CF68(&velocity, &velocity, func_003824E0(cfg.f10, cfg.fC));
    pp = &pos;
    life = cfg.h0 + func_00382468(cfg.h2);
    base_size = (s32)cfg.f8;
    size_growth = (s32)cfg.f4 + func_00382468(2);
    puff = func_L01_004637C8(pp, &velocity, cfg.f14, cfg.f18, life, base_size, size_growth, 0);
    if (puff) puff[9] = 0x40;
    puff = func_L01_004637C8(pp, &velocity, 0x80002080, cfg.f18, (s32)((f32)(cfg.h0 + func_00382468(cfg.h2)) * 0.75f), (s32)cfg.f8 >> 1, (s32)cfg.f4 >> 1, 1);
    if (puff) puff[9] = 0x40;
}
/* localdecomp:end func_L27_003FCBA0 */
