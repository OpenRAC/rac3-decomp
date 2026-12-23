#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L22_003BCF38 */
extern f32 func_0038D0B0(f32);
extern void func_0038AE20(s32, s32, s32, s32);
extern void func_003A9440(s32, unsigned long);
/* Draw callback: ramps a counter between 0 and 25 and back, and uses its sine to set the
   strength of a full-screen overlay (probably a warning pulse). */
void func_L22_003BCF38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count;
    f32 strength;
    if (*(s32 *)(pvars + 0x178) > 0) {
        count = *(s32 *)(pvars + 0x170) + 1;
        *(s32 *)(pvars + 0x170) = count;
        if (count >= 0x19) {
            *(s32 *)(pvars + 0x178) = -1;
        }
    } else {
        count = *(s32 *)(pvars + 0x170) - 1;
        *(s32 *)(pvars + 0x170) = count;
        if (count <= 0) {
            *(s32 *)(pvars + 0x178) = 1;
        }
    }
    strength = func_0038D0B0((f32)*(s32 *)(pvars + 0x170) * 3.14159274f / 60.0f);
    func_0038AE20(0x7F, 0, 0, (s32)(strength * 0.85000002f * 16.0f));
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L22_003BCF38 */

/* localdecomp:start func_L22_003BCFF8 */
__asm__(".extern D_L22_001DE6C4, 4");
__asm__(".extern D_L22_001DE6C8, 4");
__asm__(".extern D_L22_001DE6CC, 4");
__asm__(".extern D_L22_001DE6D0, 4");
__asm__(".extern D_L22_001DE6D4, 4");
extern f32 D_L22_001DE6C4;
extern s32 D_L22_001DE6C8;
extern f32 D_L22_001DE6CC;
extern s32 D_L22_001DE6D0;
extern f32 D_L22_001DE6D4;
extern s32 D_001A71A0[];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C;
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L22_003BCF38(u8 *);
extern void func_L22_003BD410(void *);
extern s32 func_L01_004561B8(void *);
extern void func_003C3938(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L22_00344050(void *, void *, void *, s32, s32, s32, f32, f32);
typedef struct { u8 pad[0x134]; s32 fire_delay; } S_3BCFF8;
/* Update of a turret-like moby: it wakes while the hero is in its cuboid, turns a joint toward
   the hero, fires a homing projectile after a delay and goes back to idle when the hero leaves. */
void func_L22_003BCFF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 joint_matrix[4];
    vu0_v4 aim_end, muzzle_dir_pos, velocity;
    u8 *hero;
    if (*(s32 *)(pvars + 0x138) != -1 && *(s32 *)(pvars + 0x130) == 0) {
        hero = D_001A4C60;
        if (func_00382380(hero, *(s32 *)(pvars + 0x138), 0) != 0 && hero[0x2564] != 3) {
            *(s32 *)(pvars + 0x170) = 0;
            *(s32 *)(pvars + 0x178) = 1;
            *(s32 *)(pvars + 0x130) = 1;
        }
    }
    if (*(s32 *)(pvars + 0x130) != 0 && *(s32 *)(pvars + 0x138) != -1) {
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x138), 0) == 0) {
            *(s32 *)(pvars + 0x130) = 0;
            *(s32 *)(pvars + 0x13C) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x130) != 0 || *(s32 *)(pvars + 0x170) != 0) {
        if (*(s32 *)(pvars + 0x130) == 0 && *(s32 *)(pvars + 0x178) != -1) *(s32 *)(pvars + 0x178) = -1;
        func_L01_00404808(func_L22_003BCF38, moby);
    }
    switch (moby[0x20]) {
    case 0:
        func_L22_003BD410(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) func_003C3938(moby, 0, 0);
        if (*(s32 *)(pvars + 0x130) != 0) func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 1) func_003C3A10(moby, 1, 0, 5);
        if (*(s32 *)(pvars + 0x130) == 0) func_L01_004450F0(moby, 5, -1);
        if (moby[0x60] & 2) {
            func_003C3938(moby, 2, 0);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            ((S_3BCFF8 *)pvars)->fire_delay = 0x6E;
            if (D_001D545C == 0x16 && *(s32 *)(pvars + 0x13C) != 0) ((S_3BCFF8 *)pvars)->fire_delay = 0x32;
            func_003C3938(moby, 2, 0);
        }
        if (*(s32 *)(pvars + 0x130) == 0) func_L01_004450F0(moby, 5, -1);
        {
        u8 *h = D_001A4BE0;
        *(f32 *)(pvars + 0x118) = func_0038D160(*(f32 *)(h + 0x80) - *(f32 *)(moby + 0x10), *(f32 *)(h + 0x84) - *(f32 *)(moby + 0x14)) - (*(f32 *)(moby + 0xF8) - 1.5707964f);
        }
        func_L01_0044E850(moby, pvars + 0xB0, 0, 0.043200001f, 0.43200004f);
        if (func_0038CAD0(pvars + 0x134) != 0) func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x13C) = 1;
            if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 5);
            func_003C2EC0(moby, 1, joint_matrix);
            func_0038CF68(&muzzle_dir_pos, &joint_matrix[1], -2.0f);
            vec_add_ba(&muzzle_dir_pos, &muzzle_dir_pos, &joint_matrix[3]);
            func_0038CF68(&aim_end, &joint_matrix[1], -120.0f);
            vec_add_ba(&aim_end, &aim_end, &joint_matrix[3]);
            vec_sub_ab(&velocity, &aim_end, &joint_matrix[3]);
            func_0038CF68(&velocity, &velocity, D_L22_001DE6C4);
            func_L22_00344050(moby, &joint_matrix[3], &velocity, D_L22_001DE6C8, D_L22_001DE6D0, D_001A71A0[0], D_L22_001DE6D4, D_L22_001DE6CC);
        }
        if (moby[0x60] & 2) func_L01_004450F0(moby, 3, -1);
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 4) func_003C3A10(moby, 4, 0, 5);
        if (*(s32 *)(pvars + 0x130) != 0) func_L01_004450F0(moby, 2, -1);
        if (moby[0x60] & 2) func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L22_003BCFF8 */

/* localdecomp:start func_L22_003BD410 */
void func_0038CB78(void *, s32, s32);
void func_003C2F58(void *, s32, void *);
void func_L01_004513A8(s32, void *, s32);
extern f32 D_L22_001DE6C0;
__asm__(".extern D_L22_001DE6C0, 4");

/* Initializes the turret: clears its active flag, sets mode flag 0x4000, stores a raised point
   from joint 1 and zeroes two 0x80 byte blocks in pvars (probably joint layers). */
void func_L22_003BD410(void *moby) {
    s32 position;
    void *pvars;

    position = moby + 0x10;
    pvars = *(void **)((u8 *)moby + 0x68);
    *(s32 *)((u8 *)pvars + 0x130) = 0;
    func_L01_004513A8(position, moby, position);
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x4000);
    func_003C2F58(moby, 1, pvars + 0x160);
    *(f32 *)((u8 *)pvars + 0x168) = (f32) ((*(f32 *)((u8 *)pvars + 0x168)) + D_L22_001DE6C0);
    func_0038CB78(pvars + 0x30, 0, 0x80);
    func_0038CB78(pvars + 0xB0, 0, 0x80);
}
/* localdecomp:end func_L22_003BD410 */
