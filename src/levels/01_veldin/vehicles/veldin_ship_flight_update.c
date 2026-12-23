#include "common.h"

/* localdecomp:start func_L01_0032ADF0 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0xF]; u8 b30; u8 p31; s16 h32; u8 p34[0x34]; u8 *p68;
    u8 p6C[0x29]; u8 b95; u16 h96; u8 p98[0x28]; u8 mC0[0x30]; f32 fF0; f32 fF4; f32 fF8; f32 fFC;
} M_32ADF0;
typedef struct { void *w0; s32 w4; M_32ADF0 *child; f32 fC; s32 w10; f32 f14; f32 f18; } P_32ADF0;
typedef struct { s32 n; u8 p4[0xC]; vu0_v4 pts[1]; } B_32ADF0;
typedef struct { u8 p0[0x34]; u16 h34; } Q_32ADF0;
extern u8 D_L01_001DCE20;
__asm__(".extern D_L01_001DCE20, 1");
extern struct { f32 x, y; } D_L01_001E0E70;
__asm__(".extern D_L01_001E0E70, 16");
extern f32 D_L01_001E0E78[1];
extern s32 D_L01_001D6694;
extern f32 D_L01_001DF950;
extern u8 *D_L01_001EA954[];
extern Q_32ADF0 *D_0016C580;
extern B_32ADF0 *D_L01_0021F6C0[];
extern void func_003C2880(void *);
extern void *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_003A56F8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_003A8220(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0045F328(s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_003EC9E0(void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_004AD7A8(void);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_0038CED8(void *);
extern void func_003C7C38(void *);
extern void func_L01_0032B2C8(u8 *);
extern s32 func_L01_003ECA10(void *);
extern void func_L01_004AA760(s32, void *);
extern void func_003A56A0(void);
extern void func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Update for a moby that runs a ship flying along a spline during a camera flythrough: spawns
   the ship moby and its parts, steers it from point to point while easing yaw and pitch, then
   ends the sequence, changes screen and removes itself. Only one instance survives
   (D_L01_001DCE20). */
void func_L01_0032ADF0(M_32ADF0 *moby) {
    P_32ADF0 *pvars = (P_32ADF0 *)moby->p68;
    switch (moby->b20) {
    case 0:
    case 1: {
        B_32ADF0 *path;
        moby->b30 = 0xFF;
        if (D_L01_001DCE20 != 0) {
            func_003C2880(moby);
            return;
        }
        D_L01_001DCE20 = 1;
        pvars->child = func_003C24B0(0xD54, 0x80);
        func_L01_00456160(pvars->child, moby);
        func_003A56F8(pvars->child);
        pvars->child->h32 = 0x28F;
        path = D_L01_0021F6C0[pvars->w4];
        pvars->child->pos = path->pts[0];
        pvars->child->fF8 = func_0038D160(path->pts[1].x - moby->pos.x, path->pts[1].y - moby->pos.y);
        func_0038D308(pvars->child->mC0, &pvars->child->fF0);
        pvars->w10 = 1;
        func_003A8220(D_L01_001EA954[0] + 0xF0000);
        func_L01_004450F0(moby, 2, -1);
        break;
    }
    case 2: {
        B_32ADF0 *path;
        f32 reverse_yaw, pitch, cos_pitch;
        vu0_v4 step;
        if (D_L01_001D6694 != 0) break;
        if (func_L01_004561B8(moby)) {
            func_L01_0045F328(0);
            func_003A52A0(0, 0x35, moby);
            func_003A52A0(1, 4, moby);
            func_L01_003EC9E0(pvars->w0);
            D_L01_001DF950 = 1.5f;
        }
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->h34 |= 1;
        reverse_yaw = func_0038DAB8(pvars->child->fF8, 3.1415927f);
        pitch = pvars->child->fF4;
        cos_pitch = func_0038D098(pitch);
        D_L01_001E0E70.x = func_0038D098(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E70.y = func_0038D0B0(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E78[0] = func_0038D0B0(pitch) * 0.72f;
        pvars->child->b95 = 0xFF;
        func_L01_00404808(func_L01_004AD7A8, pvars->child);
        path = D_L01_0021F6C0[pvars->w4];
        if (func_0038CF38(&pvars->child->pos, &path->pts[pvars->w10]) < 0.75f) pvars->w10++;
        if (path->n - 1 < pvars->w10) pvars->w10 = path->n - 1;
        vec_sub_ba(&step, &path->pts[pvars->w10], &pvars->child->pos);
        func_0038CF68(&step, &step, pvars->fC * 0.020000001f);
        vec_add_ba(&pvars->child->pos, &pvars->child->pos, &step);
        {
            f32 *r = &pvars->child->fF8;
            f32 t = func_0038D160(step.x, step.y);
            func_L01_00448890(r, &pvars->f14, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        {
            f32 *r = &pvars->child->fF4;
            f32 t = -func_0038D160(func_0038CED8(&step), step.z);
            func_L01_00448890(r, &pvars->f18, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        func_003C7C38(pvars->child);
        func_L01_0032B2C8((u8 *)pvars->child);
        if (++moby->h96 >= 0xB && func_L01_003ECA10(pvars->w0)) {
            func_L01_004AA760(0, moby);
            func_L01_004AA760(1, moby);
            func_003C2880(pvars->child);
            pvars->child = 0;
            func_003A56A0();
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
    case 3:
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->h34 &= ~1;
        D_L01_001DF950 = 1.5f;
        func_003A0EC0(6, 1, 3, 0, 0);
        func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        func_003C2880(moby);
        break;
    }
    if (pvars->child != 0) moby->pos = pvars->child->pos;
}
/* localdecomp:end func_L01_0032ADF0 */

/* localdecomp:start func_L01_0032B2C8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x10]; u8 q10[16]; u8 pad20[4]; u8 *p24; u8 pad28[0xc]; u16 h34; u8 pad36[0x62]; s32 f98; u8 pad9c[0x24]; f32 m[12]; } S_A;
extern S_A *D_L01_0023AC70[];
extern void func_003C2EC0(void *, s32, f32 *);
extern void func_003C48A8(void *, void *);
extern void func_003C7DD8(void *);
/* Moves every part moby in the list D_L01_0023AC70 onto the given ship: copies its position and
   joint 0's orientation, takes visibility and collision settings from each part's class, and
   refreshes angles and bounds. */
void func_L01_0032B2C8(u8 *ship) {
    f32 joint_matrix[16];
    s32 i = 0;
    s32 j;
    f32 *row;
    if (D_L01_0023AC70[0] != 0) {
        do {
            D_L01_0023AC70[i]->h34 &= 0xffbe;
            D_L01_0023AC70[i]->h34 |= *(u16 *)(D_L01_0023AC70[i]->p24 + 0x44) & 0x1000;
            D_L01_0023AC70[i]->f98 = *(s32 *)(D_L01_0023AC70[i]->p24 + 0x10);
            *(u128_t *)D_L01_0023AC70[i]->q10 = *(u128_t *)(ship + 0x10);
            func_003C2EC0(ship, 0, joint_matrix);
            for (j = 0, row = joint_matrix; j < 3; j++) {
                *(f32 *)((u8 *)D_L01_0023AC70[i] + (j << 4) + 0xc0) = row[0];
                *(f32 *)((u8 *)D_L01_0023AC70[i] + (j << 4) + 0xc4) = row[1];
                *(f32 *)((u8 *)D_L01_0023AC70[i] + (j << 4) + 0xc8) = row[2];
                row += 4;
            }
            func_003C48A8(&D_L01_0023AC70[i]->m[0], &D_L01_0023AC70[i]->m[12]);
            func_003C7DD8(D_L01_0023AC70[i]);
            D_L01_0023AC70[i]->f98 = 0;
            i++;
        } while (D_L01_0023AC70[i] != 0);
    }
}
/* localdecomp:end func_L01_0032B2C8 */
