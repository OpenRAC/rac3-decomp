#include "common.h"

/* localdecomp:start func_L17_003B4B88 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B4B88;
typedef struct { u8 p0[0x20]; s32 attacker; u8 p24[8]; f32 damage; } H_3B4B88;
extern s32 D_001A71A0[];
extern void func_L01_00439880(u8 *, u16 *, s32 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_0038CAD0(void *);
extern H_3B4B88 *func_L01_00447490(u8 *, s32, s32);
extern s32 func_L01_00455E18(u8 *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003C2880(u8 *);

/* Update of a breakable moby with health in its pvars: takes queued damage (the hero's scaled by
   a pvar factor), waits out a cooldown after each hit, breaks off bangles as health falls, and
   at zero throws its pieces and is deleted. */
void func_L17_003B4B88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    H_3B4B88 *hit;
    f32 damage;
    u8 *bangle_state;
    u8 *health;
    V4_3B4B88 velocity;
    V4_3B4B88 *velocity_ptr;

    if (moby[0x20] == 0) {
        u16 bangle_mask;
        s32 bangle_count;
        func_L01_00439880(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask | 0x8000;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) *(f32 *)(pvars + 0x30) = 30.0f;
        if (*(s16 *)(pvars + 0x34) <= 0) *(f32 *)(pvars + 0x30) = 30.0f;
        func_L01_004450F0(moby, 1, -1);
    }
    damage = 0.0f;
    if (func_0038CAD0(pvars + 0x158) == 0) return;
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit == 0) return;
    if (hit->damage != damage) {
        if (hit->attacker == D_001A71A0[0]) hit->damage = hit->damage * *(f32 *)(pvars + 0x154);
        damage += hit->damage;
    }
    moby[0xA8] = 0xFF;
    if (0.0f < damage) {
        *(f32 *)(pvars + 0x30) -= damage;
        health = pvars + 0x30;
        bangle_state = pvars + 0x130;
        *(s32 *)(pvars + 0x158) = (*(s32 *)(pvars + 0x150) * 5 + 2) / 6;
        if (bangle_state != 0) func_L01_00455E18(moby, bangle_state, health);
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        velocity_ptr = &velocity;
        *velocity_ptr = *(V4_3B4B88 *)(moby + 0xE0);
        func_0038CF68(velocity_ptr, velocity_ptr, 0.040000003f);
        func_L01_00451FE0(moby, *(u16 *)(moby + 0x7C), velocity_ptr, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L17_003B4B88 */
