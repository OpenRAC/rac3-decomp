/* NTSC-U counterpart of func_L01_004EF840 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"

#include "vu0.h"
typedef struct { f32 v[4]; } Vec4_3A8;
typedef struct { u8 p0[0x1C]; s32 count; u8 p20[0x20]; vu0_v4 normal; } Hit_3A8;
extern Hit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA80");
extern u8 D_001A4CD0[];
extern s32 D_L01_001EAA1C[];
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x290 - 0x100]; s32 ground;
    u8 p294[0x25C0 - 0x294]; void *moby;
} Hero_004EF3A8;
extern Hero_004EF3A8 D_001A4BE0;
#include "vu0.h"
extern s32 D_L01_001D673C;
extern vu0_q D_001A4C60[];
extern u8 D_001A4EC0[];
extern s32 D_001A71A0[];
extern void func_00388830(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);


/* localdecomp:start func_L01_004EBA68 */
typedef struct {
    u8 p0[0x18]; u8 *moby;
    s32 count;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 normal;
} Hit_004EF840;
typedef struct {
    u8 p0[0x80]; vu0_v4 v80;
    u8 p90[0xB0 - 0x90]; vu0_v4 vB0;
    u8 pC0[0x284 - 0xC0]; f32 f284;
    u8 p288[0x2C0 - 0x288]; vu0_v4 v2C0;
    vu0_v4 v2D0;
    vu0_v4 v2E0;
    vu0_v4 v2F0;
    vu0_v4 v300;
    vu0_v4 v310;
    f32 f320[2];
    f32 f328[2];
    f32 f330[2];
    f32 f338, f33C, f340, f344, f348, f34C, f350, f354;
    s32 f358;
    u8 *f35C;
    s32 f360;
    u8 p364[0x36A - 0x364]; s16 h36A, h36C, h36E;
    u8 p370[0x46C - 0x370]; u8 b46C;
    u8 p46D[0xBF0 - 0x46D]; u8 *fBF0;
    u8 pBF4[0x1470 - 0xBF4]; s16 h1470;
    u8 p1472[0x147F - 0x1472]; u8 b147F;
    u8 p1480[0x1B70 - 0x1480]; s32 f1B70;
    u8 p1B74[0x25C0 - 0x1B74]; void *moby;
    s32 state;
    u8 p25C8[4]; s32 stype;
    u8 p25D0[0x25F4 - 0x25D0]; u8 b25F4;
} Hero_004EF840;
extern s32 D_001D545C;
static __inline__ void vec_sub_ba_004EF840(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, %1"
            : "=&j"(qa), "=&j"(qb)
            : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}
void func_L01_004EBA68(void) {
    extern s32 func_L01_004E5540(void);
    extern void func_L01_004EB918_004EBA68(vu0_v4 *, vu0_v4 *, s32, f32, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern s32 func_L01_003FC760(void);
    extern s32 func_003D00C0(void);
    extern f32 func_003BE988(void *, void *);
    extern s32 func_003BF5E0(void *);
    extern void *func_0037E0B8(void *);
    extern void *func_003BF7E8(void *);
    extern f32 func_L01_0044E300(void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_0012FE98(void *, void *);
    extern f32 func_L01_0050D870(void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00388730(void *, void *);
    extern s32 func_L01_004FC388(s32, s32);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void func_003886E8(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern void func_L01_004F02A0(vu0_v4 *, f32 *);
    extern void func_L01_0050D060(void *, f32, f32, f32, s32);
    vu0_v4 low, high, tmp20, probeA, probeB, ang50, norm60;
    f32 height;
    ((Hero_004EF840 *)&D_001A4BE0)->h36E++;
    ((Hero_004EF840 *)&D_001A4BE0)->h36C++;
    qzero(&((Hero_004EF840 *)&D_001A4BE0)->v2F0);
    ((Hero_004EF840 *)&D_001A4BE0)->v2C0.x = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->v2C0.y = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->v2C0.z = 1.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f340 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f338 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f33C = 32.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->h36A = 0;
    ((Hero_004EF840 *)&D_001A4BE0)->f35C = 0;
    if (((Hero_004EF840 *)&D_001A4BE0)->f358 != 0)
        ((Hero_004EF840 *)&D_001A4BE0)->f358++;
    height = ((Hero_004EF840 *)&D_001A4BE0)->f284 * 2.2f;
    if (((Hero_004EF840 *)&D_001A4BE0)->stype == 2)
        height = ((Hero_004EF840 *)&D_001A4BE0)->f284 * 2.9f;
    if (func_L01_004E5540()) height = 0.0f;
    func_L01_004EB918_004EBA68(&high, &low, 1, height, -48.0f);
    if (func_003CE740(&high, &low, 2, ((Hero_004EF840 *)&D_001A4BE0)->moby, 0)) {
        ((Hero_004EF840 *)&D_001A4BE0)->b147F = func_L01_003FC760();
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby != 0) {
            ((Hero_004EF840 *)&D_001A4BE0)->b147F = 0;
            if (D_001D545C == 2) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18C6)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18AF)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
            }
            if (D_001D545C == 5) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1607)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1681)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x15F7)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x16BB)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 3;
            }
            if (D_001D545C == 8) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1A44)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 2;
            }
            if (D_001D545C == 10) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1645)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 3;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x162E)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 1;
            }
            if (D_001D545C == 21) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1BA9)
                    ((Hero_004EF840 *)&D_001A4BE0)->b147F = 3;
            }
        }
        ((Hero_004EF840 *)&D_001A4BE0)->h1470 = func_003D00C0();
        if (((Hero_004EF840 *)&D_001A4BE0)->h1470 == 0) {
            ((Hero_004EF840 *)&D_001A4BE0)->f350 = func_003BE988(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos, &((Hero_004EF840 *)&D_001A4BE0)->v2D0);
            if (((Hero_004EF840 *)&D_001A4BE0)->v80.z < ((Hero_004EF840 *)&D_001A4BE0)->f350 && ((Hero_004EF840 *)&D_001A4BE0)->f358 <= 0)
                ((Hero_004EF840 *)&D_001A4BE0)->f358 = 1;
            if (!func_003CE740(&high, &low, 0x24, ((Hero_004EF840 *)&D_001A4BE0)->moby, 0))
                goto after_hit;
            ((Hero_004EF840 *)&D_001A4BE0)->b147F = func_L01_003FC760();
        }
        if (((Hero_004EF840 *)&D_001A4BE0)->h1470 == 13) {
            ((Hero_004EF840 *)&D_001A4BE0)->f350 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003CE740(&high, &low, 4, ((Hero_004EF840 *)&D_001A4BE0)->moby, 0))
                goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0)->h1470 == 3) {
            ((Hero_004EF840 *)&D_001A4BE0)->f354 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003CE740(&high, &low, 4, ((Hero_004EF840 *)&D_001A4BE0)->moby, 0))
                goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0)->h1470 == 11) {
            ((Hero_004EF840 *)&D_001A4BE0)->f354 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0)->h1470 == 1) {
            if (((Hero_004EF840 *)&D_001A4BE0)->state == 126 || ((Hero_004EF840 *)&D_001A4BE0)->state == 127)
                goto after_hit;
        }
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby != 0) {
            void *p;
            if (func_003BF5E0(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby))
                ((Hero_004EF840 *)&D_001A4BE0)->h36A = 1;
            p = func_0037E0B8(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u16 *)((u8 *)p + 0x1E) & 8))
                ((Hero_004EF840 *)&D_001A4BE0)->h36A = 1;
            p = func_003BF7E8(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u32 *)((u8 *)p + 0x3C) & 8))
                ((Hero_004EF840 *)&D_001A4BE0)->h36A = 1;
        }
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->count > 0) {
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v2F0 = *(vu0_q *)&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos;
            ((Hero_004EF840 *)&D_001A4BE0)->f338 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            if (D_L01_001D673C)
                ((Hero_004EF840 *)&D_001A4BE0)->f338 = func_L01_0044E300(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos);
            ((Hero_004EF840 *)&D_001A4BE0)->f33C = func_003887C8(&((Hero_004EF840 *)&D_001A4BE0)->v80, &((Hero_004EF840 *)&D_001A4BE0)->v2F0);
            ((Hero_004EF840 *)&D_001A4BE0)->f35C = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby;
            func_0012FE98(&((Hero_004EF840 *)&D_001A4BE0)->v2C0, &((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
            ((Hero_004EF840 *)&D_001A4BE0)->f340 = func_L01_0050D870(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
            ((Hero_004EF840 *)&D_001A4BE0)->f34C = func_00388A28(((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal.x, ((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal.y);
            vec_sub_ba(&tmp20, &((Hero_004EF840 *)&D_001A4BE0)->v2F0, &((Hero_004EF840 *)&D_001A4BE0)->v80);
            if (func_00388730(&tmp20, &((Hero_004EF840 *)&D_001A4BE0)->v2C0) > 0.0f)
                ((Hero_004EF840 *)&D_001A4BE0)->f33C = -((Hero_004EF840 *)&D_001A4BE0)->f33C;
            if (((Hero_004EF840 *)&D_001A4BE0)->f33C < 0.02f) {
                ((Hero_004EF840 *)&D_001A4BE0)->h36C = 0;
                if (((Hero_004EF840 *)&D_001A4BE0)->f340 <= 0.87266463f || ((Hero_004EF840 *)&D_001A4BE0)->b25F4 != 0) {
                    ((Hero_004EF840 *)&D_001A4BE0)->h36E = 0;
                    ((Hero_004EF840 *)&D_001A4BE0)->fBF0 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby;
                }
            }
        }
    }
after_hit:
    if (((Hero_004EF840 *)&D_001A4BE0)->v80.z > ((Hero_004EF840 *)&D_001A4BE0)->f350)
        ((Hero_004EF840 *)&D_001A4BE0)->f358 = 0;
    if (((Hero_004EF840 *)&D_001A4BE0)->h36E != 0) {
        ((Hero_004EF840 *)&D_001A4BE0)->f360 = 0;
    } else {
        ((Hero_004EF840 *)&D_001A4BE0)->f360++;
        *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v300 = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v2F0;
        if (!func_L01_004FC388(0x38, 120))
            ((Hero_004EF840 *)&D_001A4BE0)->f1B70 = 0;
    }
    qzero(&((Hero_004EF840 *)&D_001A4BE0)->v2E0);
    switch (((Hero_004EF840 *)&D_001A4BE0)->b25F4) {
    case 0:
        ((Hero_004EF840 *)&D_001A4BE0)->v2E0.z = -1.0f;
        break;
    case 1:
        if (((Hero_004EF840 *)&D_001A4BE0)->v310.w != 0.0f) {
            func_003BEBF8(&((Hero_004EF840 *)&D_001A4BE0)->v310.w, 0.0f, 1.0f);
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v2E0 = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v310;
            func_003886E8((Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0)->v2C0, (Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0)->v2E0, -1.0f);
        } else {
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v2E0 = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0)->v2C0;
            func_003886E8((Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0)->v2E0, (Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0)->v2E0, -1.0f);
        }
        break;
    case 2:
        {
            f32 s = (((Hero_004EF840 *)&D_001A4BE0)->vB0.w > 0.0f) ? 1.0f : -1.0f;
            vec_sub_ba_004EF840(&((Hero_004EF840 *)&D_001A4BE0)->v2E0, &((Hero_004EF840 *)&D_001A4BE0)->vB0, &((Hero_004EF840 *)&D_001A4BE0)->v80);
            func_00388830(&((Hero_004EF840 *)&D_001A4BE0)->v2E0, &((Hero_004EF840 *)&D_001A4BE0)->v2E0, s);
        }
        break;
    }
    ((Hero_004EF840 *)&D_001A4BE0)->f344 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f348 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f330[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f330[1] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f328[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f328[1] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f320[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0)->f320[1] = 0.0f;
    if (((Hero_004EF840 *)&D_001A4BE0)->f33C < 0.25f) {
        s32 stype = ((Hero_004EF840 *)&D_001A4BE0)->stype;
        if (stype == 0 || stype == 12 || stype == 9 || stype == 7 || (stype == 4 && ((Hero_004EF840 *)&D_001A4BE0)->b46C != 0) || stype == 1) {
            s32 i;
            func_L01_004F02A0(&((Hero_004EF840 *)&D_001A4BE0)->v2C0, (f32 *)&tmp20);
            if (tmp20.y > -0.7853981852531433f && tmp20.y < 0.7853981852531433f)
                ((Hero_004EF840 *)&D_001A4BE0)->f344 = tmp20.y;
            if (tmp20.x > -0.7853981852531433f && tmp20.x < 0.7853981852531433f)
                ((Hero_004EF840 *)&D_001A4BE0)->f348 = tmp20.x;
            for (i = 0; i < 2; i++) {
                f32 yaw = 1.5707963705062866f;
                if (i == 1) yaw = -yaw;
                func_L01_0050D060(&probeA, 0.2f, yaw, 0.45f, 1);
                func_L01_0050D060(&probeB, 0.2f, yaw, -0.45f, 1);
                if (func_003CE740(&probeA, &probeB, 0x22, ((Hero_004EF840 *)&D_001A4BE0)->moby, 0)) {
                    if (D_L01_001D673C)
                        ((Hero_004EF840 *)&D_001A4BE0)->f320[i] = func_L01_0044E300(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos) - func_L01_0044E300(&((Hero_004EF840 *)&D_001A4BE0)->v2F0);
                    else
                        ((Hero_004EF840 *)&D_001A4BE0)->f320[i] = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - ((Hero_004EF840 *)&D_001A4BE0)->f338;
                    if (fabs_asm(((Hero_004EF840 *)&D_001A4BE0)->f320[i]) > 0.4f)
                        ((Hero_004EF840 *)&D_001A4BE0)->f320[i] = 0.0f;
                    func_0012FE98(&norm60, &((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
                    func_L01_004F02A0(&norm60, (f32 *)&ang50);
                    if (ang50.y > -0.7853981852531433f && ang50.y < 0.7853981852531433f)
                        ((Hero_004EF840 *)&D_001A4BE0)->f328[i] = ang50.y;
                    if (ang50.x > -0.7853981852531433f && ang50.x < 0.7853981852531433f)
                        ((Hero_004EF840 *)&D_001A4BE0)->f330[i] = ang50.x;
                } else {
                    ((Hero_004EF840 *)&D_001A4BE0)->f320[i] = 0.0f;
                    ((Hero_004EF840 *)&D_001A4BE0)->f328[i] = ((Hero_004EF840 *)&D_001A4BE0)->f344;
                    ((Hero_004EF840 *)&D_001A4BE0)->f330[i] = ((Hero_004EF840 *)&D_001A4BE0)->f348;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBA68 */
