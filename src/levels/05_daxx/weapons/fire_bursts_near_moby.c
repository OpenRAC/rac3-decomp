#include "common.h"
#include "vu0.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern void func_00382580(void *, f32, f32);

typedef struct { u8 pad[0x2A0]; s32 ids[3]; } V_3B00A8;

/* localdecomp:start func_L05_003AFF38 */
extern s32 func_0038DC20(void *, f32);
extern void func_L05_003AFC08(f32, u8 *, s32, u8 *, s32);
extern void func_00382580(void *, f32, f32);

/* When the spot is in view, sets off two fire bursts around a random point near the moby. */
void func_L05_003AFF38(u8 *moby, f32 lift, f32 spread, f32 jitter, f32 scale, s32 count, s32 flame_size, s32 blast_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 point;
    f32 view_range;
    s32 i;

    flame_size = (flame_size == 0x1FF) ? 0xFF : flame_size;
    *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
    sphere.w = scale + scale;
    view_range = 128.0f;
    if (flame_size > 128) {
        view_range = flame_size;
    }
    if (func_0038DC20(&sphere, view_range) < 0) {
        return;
    }
    func_00382580(&center, spread * 0.8f, spread * 1.2f);
    center.z += lift;
    vec_add_ba(&center, &center, moby + 0x10);
    for (i = 0; i < 2; i++) {
        func_00382580(&point, jitter * 0.75f, jitter * 1.25f);
        vec_add_ab(&point, &center, &point);
        func_L05_003AFC08(scale * 0.75f, (u8 *)&point, count, (u8 *)flame_size, blast_odds);
    }
}
/* localdecomp:end func_L05_003AFF38 */

/* localdecomp:start func_L05_003B00A8 */
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern s16 D_001CD018[];
extern u8 *D_L05_001DFB9C;
extern u8 *D_L05_001DFC80;
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_00142660[];
extern s32 D_001A7430[];
extern s32 D_00142668[];
extern u8 D_L05_001D9AE0[8];
extern u8 D_L05_001DAF30;
extern u8 D_001D66B0;
extern u8 D_L05_001E2700[];
extern u8 *D_L05_002208AC[];
extern vu0_v4 D_L05_001DE7B0 __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7B0, 4");

extern void func_L05_003B12E8(u8 *);
extern void func_L05_003B1100(u8 *);
extern void func_L05_003B1778(u8 *);
extern void func_L05_003B19E8(u8 *);
extern void func_L05_003B1A40(u8 *);
extern u8 *func_L05_003B1BD0(u8 *, void *);
extern void func_L05_003B1CF8(u8 *);
extern s32 func_L05_003B1E80(s32, s32);
extern void func_L05_003B2E40(u8 *);
extern u8 *func_L05_00362148(u8 *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void func_L05_003AFF38(u8 *, f32, f32, f32, f32, s32, s32, s32);
extern void func_L05_003B1E90(u8 *);
extern void func_L05_003B21A8(u8 *);
extern void func_L05_003B2668(u8 *);
extern void func_L05_003B29D0(u8 *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2880(void *);
extern void func_L01_0043B510(s32);
extern void func_003CA4A0();
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C4C18(void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003A1930(s32, s32, s32);
extern void func_L01_0045F1E8(s32, s32);
extern void func_003A1C28(void);
extern u8 *func_L01_00470150(void *, void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern void func_L01_004AA760(s32, void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);


/* Update of a flying boss (class 0x1A13, probably Daxx's) that circles the arena: it starts the
   fight when the hero enters its cuboid, cycles between beam sweeps and volleys of lobbed shots,
   gains phases as its health drops, and on death explodes, sets its progress flag and saves a
   checkpoint. */
void func_L05_003B00A8(u8 *moby)
{
    vu0_v4 point;
    vu0_v4 joint_matrices[4];
    vu0_v4 target_point;
    vu0_v4 offset;
    s32 joint;
    u8 *pvars;
    u8 *child;
    s32 *child_ids_start;
    s32 *child_id_ptr;
    s32 *child_ids;
    s32 i;
    s32 j;
    f32 scale;

    pvars = PTR(moby, 0x68);
    func_L05_003B12E8(moby);
    func_L05_003B1100(moby);
    if (D_001BBC40[U8(moby, 0xB0) + (D_001D545C << 4)] & 0x80) {
        s32 *first_id_ptr = (s32 *)(pvars + 0x2A0);
        u8 *last_child;
        if (D_001CD018[0] == S32(pvars, 0x2C8)) {
            func_003A1C28();
            func_003A1930(0, 1, 0x400);
        }
        for (i = 0; i < 2; i++) {
            u8 *q = D_L05_001DFB9C + (*first_id_ptr++ << 8);
            S32(q, 0x98) = 0;
            U16(q, 0x34) = (U16(q, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(q, 1);
        }
        last_child = D_L05_001DFB9C + (S32(pvars, 0x2A8) << 8);
        U16(last_child, 0x34) &= ~0x41;
        U16(last_child, 0x34) |= U16(PTR(last_child, 0x24), 0x44) & 0x1000;
        S32(last_child, 0x98) = S32(PTR(last_child, 0x24), 0x10);
        func_003C2880(moby);
        return;
    }
    switch (U8(moby, 0x20)) {
    case 1:
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        child_ids = ((V_3B00A8 *)pvars)->ids;
        child_ids_start = child_ids;
        child_ids += U8(pvars, 0x2C0);
        child = D_L05_001DFB9C + (*child_ids << 8);
        if (func_00382380(D_001A4BE0 + 0x80, S32(pvars, 0x2C4), 0) == 0) {
            break;
        }
        {
            u8 *g1 = D_001A4BE0;
            if (S32(g1, 0x25CC) == 0xE && child == PTR(g1, 0xA54)) {
                return;
            }
        }
        F32(moby, 0xF8) = func_0038D160(F32(pvars, 0x260) - F32(moby, 0x10), F32(pvars, 0x264) - F32(moby, 0x14));
        D_L05_001DAF30 = 1;
        func_L05_003B1A40(moby);
        func_L05_003B19E8(moby);
        func_L05_003B1778(moby);
        U8(pvars, 0x2B9) = 2;
        child_id_ptr = child_ids_start;
        for (j = 0; j < 2; j++) {
            child = D_L05_001DFB9C;
            child += *child_id_ptr++ << 8;
            func_L01_0044AF78(child, D_L05_001D9AE0, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
            S32(child, 0x98) = 0;
            U16(child, 0x34) = (U16(child, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(child, 1);
        }
        func_003A1C28();
        func_003A1930(S32(pvars, 0x2C8), 1, 0x400);
        {
            u8 *h = D_00142660;
            u8 *g2 = D_001A4BE0;
            S32(g2, 0x2850) = S32(h, 8);
        }
        func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(3, 4, moby, 0x1A13);
            S16(pvars, 0x2B4) = 100;
        }
        if (func_0038CB00(pvars + 0x2B4)) {
            D_001A7430[0] = D_00142668[0];
            func_L01_004450F0(moby, 6, -1);
            U16(moby, 0x34) |= 0x4000;
            break;
        }
        func_L01_00404A10(func_L05_003B1E90, moby);
        break;
    /* States 6 to 8 are the pauses between attacks. */
    case 6:
        if (func_L01_004561B8(moby)) {
            if (U8(pvars, 0x2B8) >= 2) {
                func_L01_004AAC98(3, 0, moby, 0x1A13);
            }
            U8(pvars, 0x2B9) = 1;
            S16(pvars, 0x2B4) = 100;
        }
        func_L05_003B1778(moby);
        if (U8(pvars, 0x2B8) < 2) {
            func_L05_003B2E40(moby);
            break;
        }
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 7, -1);
            break;
        }
        func_L01_00404A10(func_L05_003B1E90, moby);
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 0x11;
        }
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L05_003B1A40(moby);
            func_L05_003B19E8(moby);
            func_L05_003B1778(moby);
            U8(pvars, 0x2B9) = 2;
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(3, 0, moby, 0x1A13);
            S16(pvars, 0x2B4) = 100;
        }
        func_L05_003B1778(moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L05_003B2E40(moby);
            break;
        }
        func_L01_00404A10(func_L05_003B1E90, moby);
        break;
    /* States 9 to 14 are the beam attacks, 15 and 16 the lobbed shots. */
    case 9:
        if (func_L01_004561B8(moby)) {
            F32(pvars, 0x284) = 4.6f;
            F32(pvars, 0x290) = 22.0f;
            U8(pvars, 0x2BB) = 3;
            U8(pvars, 0x2BE) = 1;
            S16(pvars, 0x2B4) = 0x7D;
            S32(pvars, 0x270) = 0;
        }
        func_L05_003B1778(moby);
        F32(pvars, 0x248) = -0.17453292f;
        F32(pvars, 0x1C8) = 0.17453292f;
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 10, -1);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 0x75;
            func_L01_004AAC98(2, 4, moby, 0x1A13);
        }
        func_L05_003B1778(moby);
        F32(pvars, 0x248) = 0.69813168f;
        F32(pvars, 0x1C8) = -0.69813168f;
        func_L05_003B1CF8(moby);
        func_L01_00404808(func_L05_003B21A8, moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            if (U8(pvars, 0x2B8) >= 4) {
                func_L01_004450F0(moby, 11, -1);
            } else {
                U8(pvars, 0x2BE) = 0;
                func_L05_003B1A40(moby);
                func_L01_004AA760(2, moby);
                func_L01_004450F0(moby, 6, -1);
            }
        }
        break;
    case 11:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 0x75;
        }
        func_L05_003B1778(moby);
        F32(pvars, 0x248) = -0.17453292f;
        F32(pvars, 0x1C8) = 0.17453292f;
        func_L05_003B1CF8(moby);
        func_L01_00404808(func_L05_003B21A8, moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            U8(pvars, 0x2BE) = 0;
            func_L05_003B1A40(moby);
            func_L01_004AA760(2, moby);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            U8(pvars, 0x2BA) = func_00382498(0, 1);
            switch (U8(pvars, 0x2BA)) {
            case 0:
                F32(pvars, 0x27C) = func_0038DB00(F32(pvars, 0x278), 0.87266463f);
                U8(pvars, 0x2BB) = 2;
                break;
            case 1:
                F32(pvars, 0x27C) = func_0038DAB8(F32(pvars, 0x278), 0.87266463f);
                U8(pvars, 0x2BB) = 1;
                break;
            }
            F32(pvars, 0x284) = 4.6f;
            F32(pvars, 0x290) = 22.0f;
            U8(pvars, 0x2BE) = 1;
            U8(pvars, 0x2BF) = 1;
            S16(pvars, 0x2B4) = 0x96;
        }
        func_L05_003B1778(moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            switch (U8(pvars, 0x2BA)) {
            case 0:
                F32(pvars, 0x27C) = func_0038DAB8(F32(pvars, 0x278), 1.0821041f);
                break;
            case 1:
                F32(pvars, 0x27C) = func_0038DB00(F32(pvars, 0x278), 1.0821041f);
                break;
            }
            func_L01_004450F0(moby, 0xD, -1);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 200;
            func_L01_004AAC98(2, 4, moby, 0x1A13);
        }
        func_L05_003B1778(moby);
        func_L05_003B1CF8(moby);
        func_L01_00404808(func_L05_003B21A8, moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            U8(pvars, 0x2BE) = 0;
            U8(pvars, 0x2BF) = 0;
            func_L05_003B1A40(moby);
            func_L01_004AA760(2, moby);
            func_L01_004450F0(moby, 0xE, -1);
        }
        break;
    case 14:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 0x3E;
        }
        func_L05_003B1778(moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 15:
        if (func_L01_004561B8(moby)) {
            U8(pvars, 0x2BD) = func_00382498(4, 6);
            S16(pvars, 0x2B4) = 100;
            U8(pvars, 0x2BC) = 0;
        }
        joint = func_L05_003B1E80(U8(pvars, 0x2BA), 0);
        scale = F32(moby, 0x2C);
        scale = scale * 0.0009765625f;
        func_003CA4A0(moby, 1, &joint, joint_matrices);
        func_0038CE20(&point, &joint_matrices[3], scale);
        if (S16(pvars, 0x2B4) < 6) {
            u8 *r;
            *(vu0_q *)&target_point = *(vu0_q *)&point;
            scale = 3 - S16(pvars, 0x2B4) / 2;
            scale = scale * 0.8f;
            scale = scale + 1.5f;
            scale *= func_003824E0(0.9f, 1.1f);
            func_003C4C18(&target_point, 0.3f);
            r = func_L01_00470150(&target_point, moby, 0x30204080, -1, 0, 10, scale * 210000.0f, 0.0f, 0, -1, 0.92f, func_00382468(2) ? 0xD0 : 0x30, 0);
            if (r != 0) {
                r[2] = *D_L05_002208AC[0];
            }
        }
        func_L05_003B1778(moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            u8 *r;
            func_0038D000(&point, &point, moby + 0xC0);
            vec_add_ab(&point, &point, moby + 0x10);
            *(vu0_q *)&target_point = *(vu0_q *)(pvars + 0x140);
            if (func_L01_0040E570(&target_point, &D_L05_001DE7B0) > 118.80999f) {
                vec_sub_ab(&offset, &target_point, &D_L05_001DE7B0);
                offset.z = 0.0f;
                func_0038CF68(&offset, &offset, 10.9f);
                vec_add_ab(&target_point, &D_L05_001DE7B0, &offset);
            }
            r = func_L05_003B1BD0(moby, &target_point);
            if (r != 0) {
                target_point.z = F32(r, 0x18) + 0.2f;
            } else {
                target_point.z = 32.35f;
            }
            func_L05_00362148(moby, &point, &target_point, (s32)r, 0x3C, 1, U8(pvars, 0x44));
            func_L01_004AAC98(1, 0, moby, 0x1A13);
            if (U8(pvars, 0x2BC) >= U8(pvars, 0x2BD)) {
                func_L01_004450F0(moby, 0x10, -1);
            } else {
                U8(pvars, 0x2BC)++;
                S16(pvars, 0x2B4) = 0x19;
                U8(pvars, 0x2BA) ^= 1;
            }
        }
        break;
    case 16:
        if (func_L01_004561B8(moby)) {
            S16(pvars, 0x2B4) = 0x32;
        }
        func_L05_003B1778(moby);
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    /* States 17 to 19 are the death sequence; 21 finishes the fight. */
    case 17:
        if (func_L01_004561B8(moby)) {
            F32(pvars, 0x27C) = 0.0f;
            S16(pvars, 0x2B4) = 0x70;
            func_L01_004AAC98(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            func_L05_003AFF38(moby, 2.0f, 3.0f, 1.5f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
            if (S16(pvars, 0x2B4) % 42 == 0) {
                u8 *e = D_L05_001E2700;
                F32(e, 0x11A0) = 1.0f;
                S32(e, 0x11A8) = 0x19;
                S32(e, 0x11AC) = 0;
                func_L01_004AAC98(5, 0, moby, 0x1A13);
            }
        }
        func_L05_003B1778(moby);
        F32(moby, 0x18) -= 0.6f;
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 0x12, -1);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby)) {
            S32(pvars, 0x29C) = 0;
            S16(pvars, 0x2B4) = 0x19;
            func_L01_004AAC98(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            func_L05_003AFF38(moby, 0.0f, 3.0f, 1.7f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
        }
        func_L05_003B1778(moby);
        F32(moby, 0x18) -= 0.3f;
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 0x13, -1);
            break;
        }
        func_L01_00404808(func_L05_003B2668, moby);
        break;
    case 19:
        if (func_L01_004561B8(moby)) {
            S32(pvars, 0x29C) = 0;
            S16(pvars, 0x2B4) = 0x43;
            F32(pvars, 0x298) = func_00382538();
            U8(pvars, 0x2C1) = 1;
            func_L01_004AAC98(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            func_L05_003AFF38(moby, 0.0f, 5.0f, 2.0f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
        }
        if (func_0038CB00(pvars + 0x2B4)) {
            func_L01_004450F0(moby, 0x15, -1);
            break;
        }
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
        func_L01_00404808(func_L05_003B29D0, moby);
        if (U8(pvars, 0x2C1) != 0) {
            func_L01_00451FE0(moby, 0x3FFF, &D_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            {
                u8 *e = D_L05_001E2700;
                F32(e, 0x40) = 0.15f;
                S32(e, 0x48) = 0x19;
                S32(e, 0x2C) = 0;
            }
            func_0038CF68(&joint_matrices[0], moby + 0xE0, 1.0f);
            vec_add_ab(&point, moby + 0x10, &joint_matrices[0]);
            func_L01_003303B8(&point, 0, 0x19, 0, 0x28, 0x19, 0x23, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            U8(pvars, 0x2C1) = 0;
        }
        break;
    case 21:
        func_L01_0045F1E8(0, S32(pvars, 0x2CC));
        func_L01_004443E8(moby, 0, 3);
        func_L01_0043B510(U8(moby, 0xB0));
        {
            u8 *a = D_L05_001DFC80 + (S32(pvars, 0x2C4) << 7);
            func_L01_004A3610(a + 0x30, a + 0x70);
        }
        D_L05_001DAF30 = 0;
        {
            u8 *b;
            child_ids = ((V_3B00A8 *)pvars)->ids;
            b = D_L05_001DFB9C + (child_ids[2] << 8);
            U16(b, 0x34) &= ~0x41;
            U16(b, 0x34) |= U16(PTR(b, 0x24), 0x44) & 0x1000;
            S32(b, 0x98) = S32(PTR(b, 0x24), 0x10);
        }
        func_L01_004AAC98(5, 0, moby, 0x1A13);
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L05_003B00A8 */
