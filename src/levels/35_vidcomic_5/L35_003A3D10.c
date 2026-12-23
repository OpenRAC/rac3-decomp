#include "common.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern u8 D_001A4BE0[];
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern s32 func_00382498(s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L35_003A3FC8(u8 *);
extern void func_L35_003A3D10(u8 *);
extern void func_L35_003A4180(u8 *, s32);
extern void func_L35_003A3E40(u8 *);

/* localdecomp:start func_L35_003A3D10 */
#include "vu0.h"

extern s32 func_00382498(s32, s32);
extern void func_003C2F58(void *, s32, void *);

extern f32 func_L30_0034C9F8(void *);
extern u8 *D_L35_001DF980;

typedef struct {
    s32 cuboid_from;
    s32 cuboid_to;
    f32 angle_from;
    f32 angle_to;
    u8 pad10[8];
    s32 delay;
    s32 kind;
} E_003A3D10;

/* Chooses the enemy's next attack (random or in turn), works out the angles from its point 2 to
   the attack's two target cuboids and sets the delay before it. */
void func_L35_003A3D10(u8 *moby) {
    u8 *pvars;
    E_003A3D10 *attack;
    vu0_v4 to_target;

    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(pvars + 0x184) != 0) {
        *(s32 *)(pvars + 0x180) = func_00382498(0, *(s32 *)(pvars + 0x188) - 1);
    } else {
        *(s32 *)(pvars + 0x180) = (*(s32 *)(pvars + 0x180) + 1) % *(s32 *)(pvars + 0x188);
    }
    attack = (E_003A3D10 *)(pvars + 0x100) + *(s32 *)(pvars + 0x180);
    if (attack->kind != 2) {
        func_003C2F58(moby, 2, &to_target);
        vec_sub_ba(&to_target, D_L35_001DF980 + attack->cuboid_from * 128 + 0x30, &to_target);
        attack->angle_from = func_L30_0034C9F8(&to_target);
        func_003C2F58(moby, 2, &to_target);
        vec_sub_ba(&to_target, D_L35_001DF980 + attack->cuboid_to * 128 + 0x30, &to_target);
        attack->angle_to = func_L30_0034C9F8(&to_target);
    }
    *(s32 *)(pvars + 0x19C) = (attack->delay * 5 + 2) / 6;
}
/* localdecomp:end func_L35_003A3D10 */

/* localdecomp:start func_L35_003A3E40 */
#include "vu0.h"

extern f32 D_001A4C64[];
extern void func_L31_003473F0(void *, f32, f32);
extern f32 D_L35_001DEA04;
__asm__(".extern D_L35_001DEA04, 4");
extern f32 D_L35_001DEA2C;
__asm__(".extern D_L35_001DEA2C, 4");
extern f32 D_L35_001DEA54;
__asm__(".extern D_L35_001DEA54, 4");

/* Common upkeep of the enemy: flashes and takes damage (dying in state 0x42, else flinching with
   a push), dies if it falls below its home height, stays in the hero's y plane and keeps the
   hero from overlapping it. */
void func_L35_003A3E40(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 damage;
    f32 push[4] __attribute__((aligned(16)));

    pvars = *(u8 **)(moby + 0x68);
    func_0038CAD0(pvars + 0xF4);
    func_L01_0044ABD0(moby, pvars + 0x40);
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (moby[0x20] != 0x42 && *(s32 *)(pvars + 0xF4) == 0) {
                *(s32 *)(pvars + 0xF4) = 0xC;
                *(f32 *)pvars = *(f32 *)pvars - damage;
                func_003C4A40(moby, pvars + 0x40);
                if (*(f32 *)pvars <= 0.0f) {
                    func_L35_003A4180(moby, 0x42);
                    func_0038CF68(pvars + 0xE0, hit + 0x10, D_L35_001DEA04);
                } else {
                    func_L35_003A4180(moby, 1);
                    func_0038CF68(push, hit + 0x10, D_L35_001DEA2C);
                    vec_add_ab(pvars + 0xE0, pvars + 0xE0, push);
                }
            }
        }
    }
    if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0xD8) - 2.0f) {
        if (moby[0x20] != 0x42) {
            func_L35_003A4180(moby, 0x42);
        }
    }
    *(f32 *)(moby + 0x14) = D_001A4C64[0];
    if (moby[0x20] != 0x42) {
        func_L31_003473F0(moby + 0x10, D_L35_001DEA54, D_L35_001DEA54);
    }
}
/* localdecomp:end func_L35_003A3E40 */

/* localdecomp:start func_L35_003A3FC8 */
#include "vu0.h"

typedef struct V_003A3FC8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A3FC8;

typedef struct E_003A3FC8 {
    s32 cuboid_from;
    s32 cuboid_to;
    f32 angle_from;
    f32 angle_to;
    s32 pad[3];
    s32 kind;
} E_003A3FC8;

typedef struct O_003A3FC8 {
    u8 pad0[0xD0];
    u8 d0[0x30];
    E_003A3FC8 e[4];
    s32 attack;
    s32 x184;
    s32 attack_count;
    s32 x18C;
    s32 x190;
    s32 x194;
    s32 x198;
    s32 x19C;
} O_003A3FC8;

extern u8 *D_L35_001DF980;
extern s32 D_L35_001DEA38;
__asm__(".extern D_L35_001DEA38, 4");
extern f32 D_L35_001DEA1C;
__asm__(".extern D_L35_001DEA1C, 4");
extern V_003A3FC8 D_L35_001E1D80 __attribute__((section(".sdata")));
extern void func_L31_00346998(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L30_0034C9F8(void *);

/* Sets up the enemy's attacks: counts the usable entries and records the angles from its point 2
   to each one's two target cuboids. */
void func_L35_003A3FC8(u8 *moby) {
    O_003A3FC8 *pvars = *(O_003A3FC8 **)(moby + 0x68);
    V_003A3FC8 to_target;
    s32 i;

    func_L31_00346998(moby, pvars->d0);
    pvars->x194 = 0;
    pvars->attack = -1;
    pvars->x198 = 0;
    pvars->x19C = 0;
    pvars->attack_count = 0;
    for (i = 0; i < 4; i++) {
        if (pvars->e[i].cuboid_from != -1 && pvars->e[i].cuboid_to != -1) {
            pvars->attack_count = i + 1;
            func_003C2F58(moby, 2, &to_target);
            vec_sub_ba(&to_target, D_L35_001DF980 + pvars->e[i].cuboid_from * 128 + 0x30, &to_target);
            pvars->e[i].angle_from = func_L30_0034C9F8(&to_target);
            func_003C2F58(moby, 2, &to_target);
            vec_sub_ba(&to_target, D_L35_001DF980 + pvars->e[i].cuboid_to * 128 + 0x30, &to_target);
            pvars->e[i].angle_to = func_L30_0034C9F8(&to_target);
        } else if (pvars->e[i].kind == 2) {
            pvars->attack_count = i + 1;
        }
    }
    if (D_L35_001DEA38 == 0) {
        qzero(&D_L35_001E1D80);
        D_L35_001DEA38 = 1;
        D_L35_001E1D80.z += D_L35_001DEA1C;
    }
}
/* localdecomp:end func_L35_003A3FC8 */
