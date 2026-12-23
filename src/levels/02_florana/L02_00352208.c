#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_00352208 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00408C98(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);

/* Draw callback of a thrown projectile: sets the two edges of its trail 1.5 units to either
   side, horizontally, and draws the trail from the 16-entry history. */
void func_L02_00352208(u8 *projectile) {
    u8 *pvars = *(u8 **)(projectile + 0x68);
    u8 *owner_pvars = *(u8 **)(*(u8 **)(projectile + 0xB8) + 0x68);
    vu0_v4 side;

    vec_sub_ba(&side, pvars + 0x30, projectile + 0x10);
    side.z = 0.0f;
    func_0038CF68(&side, &side, 1.0f);
    func_0038CF68(&side, &side, 1.5f);
    *(vu0_v4 *)(owner_pvars + 0x700) = side;
    *(f32 *)(owner_pvars + 0x70C) = 1.0f;
    vec_sub_ba(&side, pvars + 0x30, projectile + 0x10);
    side.z = 0.0f;
    func_0038CF68(&side, &side, 1.0f);
    func_0038CF68(&side, &side, -1.5f);
    *(vu0_v4 *)(owner_pvars + 0x6F0) = side;
    *(f32 *)(owner_pvars + 0x6FC) = 1.0f;
    func_L01_00408C98(owner_pvars + 0x6F0, 0x10, owner_pvars + 0x2F0, owner_pvars + 0x4F0, *(s32 *)(owner_pvars + 0x2E8), *(s32 *)(owner_pvars + 0x2EC),
                      0x2096006B, 0x450030, *(f32 *)(owner_pvars + 0x2E4), 5);
}
/* localdecomp:end func_L02_00352208 */

/* localdecomp:start func_L02_00352320 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_352320;
typedef struct { char pad0[0x2E4]; s32 f2E4; s32 f2E8; s32 f2EC; V4_352320 hist[16]; } P_352320;
typedef struct { char pad0[0x10]; V4_352320 v10; char pad20[0x98]; struct { char pad[0x68]; P_352320 *p68; } *fB8; } O_352320;
extern void func_003C3FC0(void *a, V4_352320 *b);
/* Records the projectile's position in the next slot of the 16-entry trail history in its
   owner's pvars, with an identity rotation. */
void func_L02_00352320(O_352320 *projectile) {
    P_352320 *owner_pvars;
    V4_352320 angles;
    owner_pvars = *(P_352320 **)((char *)projectile->fB8 + 0x68);
    owner_pvars->f2E4 = 0;
    owner_pvars->f2E8 = (owner_pvars->f2E8 + 1) % 16;
    if (owner_pvars->f2EC < 16) owner_pvars->f2EC++;
    angles.x = 0; angles.y = 0; angles.z = 0; angles.w = 0;
    func_003C3FC0((char *)owner_pvars + 0x4F0 + owner_pvars->f2E8 * 16, &angles);
    *(V4_352320 *)((char *)owner_pvars + 0x2F0 + owner_pvars->f2E8 * 16) = projectile->v10;
}
/* localdecomp:end func_L02_00352320 */

/* localdecomp:start func_L02_003523D0 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L02_001D66B0[2];

/* Empties the 16-entry trail history that the thrown projectile keeps in its owner's pvars:
   resets the head, count and timer and zeroes the positions at the old head and in slot 0. */
void func_L02_003523D0(u8 *projectile) {
    u8 *owner_pvars = *(u8 **)(*(u8 **)(projectile + 0xB8) + 0x68);
    u128_t *zero;
    s32 i;
    zero = (u128_t *)D_L02_001D66B0;
    for (i = 0xF; i >= 0; i--) {
        *(u128_t *)(owner_pvars + 0x2F0 + *(s32 *)(owner_pvars + 0x2E8) * 16) = *zero;
        *(s32 *)(owner_pvars + 0x2E8) = 0;
        *(s32 *)(owner_pvars + 0x2EC) = 0;
        *(s32 *)(owner_pvars + 0x2E4) = 0;
    }
}
/* localdecomp:end func_L02_003523D0 */

/* localdecomp:start func_L02_00352418 */
extern void func_L02_00352208(u8 *);
typedef struct { vu0_v4 v0, v1, v2; f32 pad[2]; u8 b38, b39; u16 h3a; } St_352418;
extern u8 D_001A30B0[];
extern u8 D_001A30B0_00352418[];
typedef struct { u8 pad0[0xD0]; vu0_v4 vD0; u8 pad1[0x25C0 - 0xE0]; s32 f25C0; } G_352418;
extern G_352418 D_001A4BE0;
extern u8 *D_L02_001DFA50;
__asm__(".extern D_L02_001DFA50, 16");
extern s32 D_L02_001DE4C0;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern u8 *func_00382348(void *);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_003C2880(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C7C38(void *);
extern void func_003D4D00(void *, f32, s32, void *, void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00404808(void (*)(void *), void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern f32 func_L01_00447878(void *, void *, s32, f32, f32);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern void func_L01_004CB358(void);
extern void func_L01_00456160(u8 *, u8 *);

/* Update of a thrown projectile that homes on its target and then flies back to its owner. It
   damages what it touches, keeps a flight sound and two after-image mobys going, records a
   trail, and removes the effects when it arrives back. */
void func_L02_00352418(u8 *moby) {
    u8 *pvars;
    St_352418 ray;
    vu0_v4 old_up, v50, v60, v70;
    s32 i;
    u8 **moby_list;
    f32 speed;
    s32 damage;
    u8 **p;
    u8 *target, *pos;

    *(u16 *)(moby + 0x34) |= 0x100;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1 && func_0038CF38(moby + 0x10, pvars + 0x30) < 1.5f && *(u16 *)(moby + 0x96) >= 3) {
        func_003C2EC0(*(u8 **)(moby + 0xB8), 0, &ray);
        old_up = *(vu0_v4 *)(moby + 0xE0);
        v50 = ray.v2;
        func_003C4098(moby + 0xE0, &old_up, &v50, 0.25f);
        func_0038CF68(moby + 0xE0, moby + 0xE0, 1.0f);
        func_0038D890(moby + 0xC0, moby + 0xC0, moby + 0xE0, -0.76794493f);
        func_0038D890(moby + 0xD0, moby + 0xD0, moby + 0xE0, -0.76794493f);
    } else {
        ray.v0 = *(vu0_v4 *)D_L02_001D66B0;
        ray.v0.z = 1.0f;
        ray.v1 = *(vu0_v4 *)(moby + 0xE0);
        func_003C4098(moby + 0xE0, &ray.v1, &ray.v0, 0.041f);
        func_0038CF68(moby + 0xE0, moby + 0xE0, 1.0f);
        func_0038D890(moby + 0xC0, moby + 0xC0, moby + 0xE0, -0.76794493f);
        func_0038D890(moby + 0xD0, moby + 0xD0, moby + 0xE0, -0.76794493f);
    }
    {
        s32 id = *(s32 *)(pvars + 0x24);
        u8 *e;
        if (id == -1 || (e = D_001A30B0 + (id << 7), *(u8 **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            *(s32 *)(pvars + 0x24) = func_003A52A0(0, 4, moby);
        }
    }
    func_003C2F58(moby, 0, &ray);
    func_0038CF68(&ray.v1, pvars, 0.5f);
    func_0038CE20(&ray.v1, &ray.v1, 2.0f);
    ray.v1.w = 5627.9248f;
    damage = func_00382348(*(u8 **)(moby + 0xB8))[0x15];
    func_L01_00446760(&ray.v2, moby, 0x10001, (f32)damage, &ray.v1);
    ray.b39 = 1;
    ray.h3a = *(u16 *)(moby + 0xAA);
    ray.b38 = 0;
    func_003D4D00(&ray, 0.35f, 0, *(u8 **)(moby + 0xB8), &ray.v2);
    /* State 0 flies out to the target; state 1 flies back. */
    if (moby[0x20] == 0) {
        *(u16 *)(moby + 0x96) += 1;
        func_003C4138((f32 *)(pvars + 0x14), 0.1f, 0.0075f);
        speed = func_0038CEA8(pvars);
        *(f32 *)(pvars + 8) = func_L01_00447878(moby + 0x10, pvars + 0x30, 0, speed, 0.0f);
        moby_list = &D_L02_001DFA50;
        func_0038CF68(pvars, pvars, func_0038CEA8(pvars));
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        vec_sub_ba(&v50, pvars + 0x30, moby + 0x10);
        v50.z = 0.0f;
        func_0038CF68(&v60, pvars, 1.0f);
        func_L01_0044C280(pvars, pvars, &v50, 0, *(f32 *)(pvars + 0x14));
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                func_003C7C38(*p);
            }
            p++;
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x30) < 1.5f || func_L01_003FB640(&ray, 2, moby, 0.25f) != 0) {
            *(u16 *)(moby + 0x96) = 0;
            moby[0x20] = 1;
            *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(moby + 0xB8) + 0x10);
            *(f32 *)(pvars + 0x14) = 0.0025f;
        }
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                func_003C7C38(*p);
            }
            p++;
        }
        if (func_L01_003FB640(&ray, 2, moby, 0.25f) != 0) {
            *(u16 *)(moby + 0x96) = 0;
            moby[0x20] = 1;
            *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(moby + 0xB8) + 0x10);
            *(f32 *)(pvars + 0x14) = 1.0f;
        }
        func_L01_004CB358();
        if (func_0038CF38(moby + 0x10, pvars + 0x30) > 4.0f) {
            if (*(s32 *)(pvars + 0x20) == D_001A4BE0.f25C0) {
                *(vu0_v4 *)(pvars + 0x30) = D_001A4BE0.vD0;
            } else {
                u8 *o = func_00382348(*(u8 **)(pvars + 0x20));
                *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(pvars + 0x20) + 0x10);
                if (o != 0) *(f32 *)(pvars + 0x38) += *(f32 *)(o + 0x10);
            }
        }
    } else if (moby[0x20] == 1) {
        *(u16 *)(moby + 0x96) += 1;
        target = pvars + 0x30;
        pos = moby + 0x10;
        func_003C4138((f32 *)(pvars + 0x14), 0.35f, 0.0075f);
        func_003C2F58(*(u8 **)(moby + 0xB8), 0, &v50);
        *(vu0_v4 *)(pvars + 0x30) = v50;
        func_0038CF68(pvars, pvars, func_0038CEA8(pvars));
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        vec_sub_ba(&v60, pvars + 0x30, moby + 0x10);
        v60.z = 0.0f;
        func_0038CF68(&v70, pvars, 1.0f);
        func_L01_0044C280(pvars, pvars, &v60, 0, *(f32 *)(pvars + 0x14));
        *(f32 *)(pvars + 8) = func_L01_00447878(pos, target, 0, func_0038CEA8(pvars), 0.0f);
        if (func_0038CF38(pos, target) < 3.0f || *(u16 *)(moby + 0x96) >= 0x12D) {
            s32 id;
            u8 *e;
            moby[0x20] = 0;
            *(u16 *)(moby + 0x96) = 0;
            if (*(u8 **)(pvars + 0x18) != 0) {
                func_003C2880(*(u8 **)(pvars + 0x18));
                *(s32 *)(pvars + 0x18) = 0;
            }
            if (*(u8 **)(pvars + 0x1C) != 0) {
                func_003C2880(*(u8 **)(pvars + 0x1C));
                *(s32 *)(pvars + 0x1C) = 0;
            }
            (*(u8 **)(moby + 0xB8))[0xBC] = 0;
            id = *(s32 *)(pvars + 0x24);
            if (id != -1) {
                e = D_001A30B0_00352418 + (id << 7);
                if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    func_003A4F28(id);
                }
            }
            *(s32 *)(pvars + 0x24) = -1;
            *(u16 *)(moby + 0x34) |= 2;
            return;
        }
    }
    if (*(u8 **)(pvars + 0x18) == 0) {
        *(u8 **)(pvars + 0x18) = func_003C24B0(0x175C, 0x80);
        func_L01_00456160(*(u8 **)(pvars + 0x18), moby);
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 0x100;
        (*(u8 **)(pvars + 0x18))[0x23] = 0x20;
        *(u8 **)(pvars + 0x1C) = func_003C24B0(0x175C, 0x80);
        func_L01_00456160(*(u8 **)(pvars + 0x1C), moby);
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 0x100;
        (*(u8 **)(pvars + 0x1C))[0x23] = 0x10;
    } else {
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xC0) = *(vu0_v4 *)(moby + 0xC0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xD0) = *(vu0_v4 *)(moby + 0xD0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xE0) = *(vu0_v4 *)(moby + 0xE0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0x10) = *(vu0_v4 *)(moby + 0x10);
        func_0038CF68(&v50, pvars, -0.5f);
        vec_add_ba(*(u8 **)(pvars + 0x18) + 0x10, *(u8 **)(pvars + 0x18) + 0x10, &v50);
        func_003C7C38(*(u8 **)(pvars + 0x18));
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xC0) = *(vu0_v4 *)(moby + 0xC0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xD0) = *(vu0_v4 *)(moby + 0xD0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xE0) = *(vu0_v4 *)(moby + 0xE0);
        vec_add_ba(*(u8 **)(pvars + 0x1C) + 0x10, *(u8 **)(pvars + 0x18) + 0x10, &v50);
        func_003C7C38(*(u8 **)(pvars + 0x1C));
    }
    if ((D_L02_001DE4C0 & 1) == 0) func_L02_00352320((void *)moby);
    func_L01_00404808((void (*)(void *))func_L02_00352208, moby);
}
/* localdecomp:end func_L02_00352418 */
