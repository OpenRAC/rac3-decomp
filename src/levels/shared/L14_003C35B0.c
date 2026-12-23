#include "common.h"

/* localdecomp:start func_L14_003C35B0 */
#include "vu0.h"

typedef struct {
    f32 pulse_phase; /* 0x00 */
    f32 base_height; /* 0x04 */
    f32 f8;          /* 0x08 */
    f32 fC;          /* 0x0C */
    s32 path;        /* 0x10 */
    s32 point;       /* 0x14 */
    f32 speed;       /* 0x18 */
} V_003C35B0;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} P_003C35B0;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 state;       /* 0x20 */
    u8 pad21[3];
    u8 *parent;     /* 0x24 */
    u8 pad28[0xC];
    u16 flags;      /* 0x34 */
    u8 pad36[0x32];
    V_003C35B0 *vars; /* 0x68 */
    u8 pad6C[0xC];
    s32 color;      /* 0x78 */
    u8 pad7C[0x1C];
    s32 x98;        /* 0x98 */
    u8 pad9C[0x14];
    u8 xB0;         /* 0xB0 */
} M_003C35B0;

extern s32 D_001D545C;
extern s32 D_001D6694;
extern u8 D_001BBC40[];
extern s32 D_00142C48[];
extern s32 D_00142C4C[];
extern s32 D_00142C5C[];
__asm__(".extern D_L14_001DEBD0, 4");
extern f32 D_L14_001DEBD0;
extern f32 D_L14_001DEBD4;
extern P_003C35B0 *D_L14_0021DF80[];
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_004436F4(void *);

/* Update of a bobbing, color-pulsing object. On level 0x10, once progress bit 0x4000 is set, it
   follows its path point by point, slowing near the end. In other cases it is removed or hidden
   depending on the level and progress flags. */
void func_L14_003C35B0(M_003C35B0 *moby) {
    V_003C35B0 *pvars = moby->vars;
    P_003C35B0 *path;
    vu0_v4 next_point;
    vu0_v4 step;
    f32 pulse;

    if (moby->state == 0 && D_001D545C == 0x10) {
        if (D_001BBC40[moby->xB0 + 0x100] & 0x80) {
            func_003C2880(moby);
            return;
        }
        pvars->base_height = moby->pos.z;
        func_L01_004450F0(moby, 1, -1);
    }
    if (D_001D6694 == 2 && D_001D545C == 0x16) {
        moby->x98 = 0;
        moby->flags = (moby->flags | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
    }
    if (D_001D545C == 0x16 && D_00142C5C[0] < 0) {
        func_003C2880(moby);
        return;
    }
    if (D_001D545C == 0xE && (D_00142C48[0] & 0x800)) {
        func_003C2880(moby);
        return;
    }
    if (D_001D545C == 0x10) {
        if (!(D_00142C4C[0] & 0x4000) || D_001D6694 == 2) {
            moby->x98 = 0;
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        } else {
            moby->flags &= ~0x41;
            moby->flags |= *(u16 *)(moby->parent + 0x44) & 0x1000;
            moby->x98 = *(s32 *)(moby->parent + 0x10);
        }
    }
    if (moby->state != 2) {
        func_L01_0044EAE0(moby, &pvars->f8, &pvars->fC, D_L14_001DEBD0, D_L14_001DEBD4 * 0.017453292f * 0.0200000014f, pvars->base_height);
    }
    pvars->pulse_phase = func_0038DAB8(pvars->pulse_phase, 0.0349065885f);
    pulse = func_0038D0B0(pvars->pulse_phase);
    moby->color = func_0038DBD8(0x8000A0A0, 0x80005050, (pulse + 1.0f) * 0.5f);
    if (D_001D545C == 0x10 && moby->state == 1 && (D_00142C4C[0] & 0x4000) && D_001D6694 != 2) {
        pvars->speed = 0.24000001f;
        func_L01_004450F0(moby, 2, -1);
    }
    if (D_001D545C == 0x10 && moby->state == 2) {
        path = D_L14_0021DF80[pvars->path];
        if (pvars->point >= path->count) {
            func_L01_004450F0(moby, 3, -1);
            return;
        }
        next_point = *(path->pts + pvars->point);
        vec_sub_ba(&step, &next_point, &moby->pos);
        func_0038CF68(&step, &step, pvars->speed);
        vec_add_ab(&moby->pos, &moby->pos, &step);
        if (func_0038CF38(&moby->pos, &next_point) < 0.5f) {
            pvars->point++;
        }
        if (pvars->point >= path->count - 6 && pvars->speed >= 0.0600000024f) {
            pvars->speed -= 0.00320000015f;
        }
        func_L01_004436F4(moby);
    }
}
/* localdecomp:end func_L14_003C35B0 */
