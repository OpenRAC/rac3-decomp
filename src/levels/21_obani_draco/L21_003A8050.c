#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A8050;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
} C_003A8050;
typedef struct P_003A8050 {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xE];
    u8 b44;
    u8 b45;
    u8 b46;
    u8 pad47[0x69];
    V4_003A8050 vB0;
    s32 wC0;
    s16 hC4;
    u8 padC6[0xA];
    V4_003A8050 vD0;
    u8 padE0;
    u8 bE1;
    u8 bE2;
    u8 padE3[0x25];
    s16 h108;
    u8 pad10A[0x9A];
    f32 f1A4;
    f32 f1A8;
    f32 f1AC;
    u8 pad1B0[0x18];
    s32 w1C8;
    u8 pad1CC[0x64];
    V4_003A8050 v230;
    s32 w240;
    f32 v244[4];
    u8 pad254[0xAC];
    s8 b300;
    s8 b301;
    u8 pad302[4];
    s16 h306;
    f32 f308;
    s16 h30C;
    u8 pad30E[0xA];
    f32 f318;
} P_003A8050;
typedef struct M_003A8050 {
    u8 pad0[0x10];
    V4_003A8050 pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    C_003A8050 *cls;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0xD];
    u8 anim;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    P_003A8050 *pv;
    u8 pad6C[0x28];
    u8 b94;
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xC];
    u8 bA8;
    u8 padA9[0xF];
    s32 wB8;
    u8 padBC[4];
    V4_003A8050 vC0;
    V4_003A8050 vD0;
    u8 padE0[0x18];
    f32 fF8;
} M_003A8050;
typedef struct {
    u8 pad0[0x25C0];
    M_003A8050 *m25C0;
    u8 pad25C4[0x28C];
    s32 w2850;
} H_003A8050;
typedef struct { s32 w0; s32 w4; s32 w8; } G_003A8050;

typedef struct S_003A80D0 {
    u8 pad00[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xD0 - 0x36];
    u8 bD0[0x11];
    u8 bE1;
    u8 bE2;
    u8 padE3[0x280 - 0xE3];
    u8 b280[0x84];
    s16 h304;
    u8 pad306[8];
    s16 h30E;
} S_003A80D0;
typedef struct T_003A80D0 {
    u8 pad00[0x20];
    s32 w20;
    u8 pad24[8];
    f32 amount;
} T_003A80D0;

/* localdecomp:start func_L21_003A8050 */
#include "vu0.h"

extern H_003A8050 D_001A4BE0;

extern G_003A8050 D_00142660;
extern s32 D_001A7430[];
extern M_003A8050 *D_001A71A0[];
extern V4_003A8050 D_001D66B0;
extern f32 D_L21_001DCF40;
__asm__(".extern D_L21_001DCF40, 16");
extern f32 D_L21_001DCF44;
__asm__(".extern D_L21_001DCF44, 16");
extern s32 D_L21_001EC4C0[];
extern s32 D_001D6694;
extern s32 D_L21_001E1030;
__asm__(".extern D_L21_001E1030, 4");
extern s32 D_L21_001E1034;
__asm__(".extern D_L21_001E1034, 4");

extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445170(void *, s32);
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_00448070(s32, s32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(f32, void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045A7A8(f32, void *, void *);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_0045BD78(f32, f32, f32, f32, void *);
extern void func_L01_0046C470(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004BA800(void);
extern void func_L21_00339190(void *, void *, s32);
extern s32 func_L21_00339248(s32);
extern s32 func_L21_00339258(s32, s32, s32);
extern void func_L21_003392E0(s32);
extern s32 func_L21_003393C0(s32);
extern s32 func_L21_003A97E8(u8 *arg0);
extern void func_L21_003A9B20(void *o_);
extern void func_L21_003A9E88(u8 *);
extern s32 func_L21_003AA068(void *);
extern void func_L21_003B1118(void *, s32, void *, void *, f32, f32);
extern void func_L21_003B1518(void *, s32, void *, void *, f32, f32);
extern void func_L21_003B1A00(void *, void *, f32, f32);

#define FRAMES(x) (((x) * 5 + 2) / 6)

/* Per-frame update of the level's boss: reacts to the commanded mode (byte +0x95), runs the
   state machine (moves, shots, melee, hits and death), comments on the hero's health and keeps
   itself inside the arena. */
void func_L21_003A8050(M_003A8050 *moby) {
    V4_003A8050 start_position;
    V4_003A8050 point;
    V4_003A8050 velocity;
    P_003A8050 *pvars;
    s32 hit_count;

    if (func_L21_003A97E8(moby) != 0) {
        return;
    }
    if (moby->b95 != 9) {
        if (D_001D6694 == 2) {
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            return;
        }
        if (func_L01_004BA800() == 0) {
            C_003A8050 *c = moby->cls;
            moby->h34 &= 0xFFBE;
            moby->h34 |= c->h44 & 0x1000;
            moby->w98 = c->w10;
        }
    }
    func_L21_003A9B20(moby);
    start_position = moby->pos;
    pvars = moby->pv;
    if (D_L21_001E1034 == 0) {
        D_L21_001E1034 = 1;
        D_L21_001E1030 = D_001A7430[0];
    }
    switch (moby->b95) {
    case 0:
    case 1:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            if (func_00382468(10) != 0) {
                func_L01_004450F0(moby, 4, -1);
            } else {
                func_L01_004450F0(moby, 5, -1);
            }
            if (moby->wB8 != 0 && func_L21_00339248(moby->wB8) == 0) {
                pvars->h306 = 100;
            }
        }
        break;
    case 2:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            pvars->h306 = 100;
            func_L01_004450F0(moby, 0x13, -1);
        }
        if (moby->state == 0x13 && func_0038CB00(&pvars->h306) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 3:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x32;
            func_L01_004450F0(moby, 0x12, -1);
        }
        if (moby->state == 0x12 && func_0038CB00(&pvars->h306) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 4:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x25;
            func_L01_004450F0(moby, 0x11, -1);
        }
        if (moby->state == 0x11 && func_0038CB00(&pvars->h306) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 5:
        if (func_L21_003AA068(moby) != 0) {
            break;
        }
        if (moby->state == 0x18) {
            if (moby->b94 == 0x15 || moby->b94 == 0x16 || moby->b94 == 0x10 || moby->b94 == 0xB) {
                func_L01_00445170(moby, 0);
            }
            break;
        }
        if (func_L01_004561E0(moby) != 0) {
            pvars->h30C = 0;
            pvars->h306 = 500;
            func_L01_004450F0(moby, 0x14, -1);
        } else {
            if (moby->state == 1) {
                func_L01_004450F0(moby, 0x14, -1);
            } else if (moby->state == 0xD) {
                if (func_0038CB00(&pvars->h306) != 0) {
                    func_L01_004450F0(moby, 0x10, -1);
                }
                func_L01_0045A748(moby, &pvars->vB0);
                if (func_0038CF38(&moby->pos, &pvars->vB0) <= 5.0f) {
                    func_L01_004450F0(moby, 0x14, -1);
                }
            } else if (moby->state == 0x14 && moby->anim == 9 && (moby->b60 & 2)) {
                func_L01_004450F0(moby, 0x10, -1);
            } else if (moby->state == 0x10 && (moby->b60 & 2)) {
                if (pvars->h30C != 0) {
                    func_L01_004450F0(moby, 0xB, -1);
                } else {
                    func_L01_004450F0(moby, 1, 0);
                }
            } else if (moby->state == 0xB && (moby->b60 & 2)) {
                func_L01_004450F0(moby, 1, 0);
            } else if ((moby->b94 == 0xE || moby->b94 == 0xF) && moby->state == 1) {
                func_L01_004450F0(moby, 0xD, -1);
            }
        }
        break;
    case 7:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x32;
            pvars->f308 = 0.02f;
            moby->h34 |= 0x808;
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
            func_L01_004450F0(moby, 0x17, -1);
        }
        if (func_0038CB00(&pvars->h306) != 0) {
            s8 c;
            moby->b23 = 0;
            moby->f2C = moby->cls->f24;
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            moby->h34 |= 2;
            c = pvars->b301;
            if (c == 0) {
                pvars->b300 = 0;
            } else if (c == 1) {
                pvars->b300 = c;
            }
            moby->bA8 = 0xFF;
            pvars->h108 = 0;
            func_L01_004450F0(moby, 1, 9);
            return;
        }
        moby->b23 = func_L01_00448070(0, 0x80, pvars->h306 * pvars->f308);
        break;
    case 8:
        if (moby->state == 0x18 || func_L21_003AA068(moby) != 0) {
            break;
        }
        if (func_L01_004561E0(moby) != 0 || moby->state == 1) {
            pvars->h306 = 100;
            pvars->f308 = 0.01f;
            moby->h34 |= 0x808;
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
            D_L21_001E1030 = D_001A7430[0];
            func_L01_004450F0(moby, 0x17, -1);
        }
        {
            C_003A8050 *c = moby->cls;
            moby->h34 &= 0xFFBE;
            moby->h34 |= c->h44 & 0x1000;
            moby->w98 = c->w10;
        }
        if (func_0038CB00(&pvars->h306) != 0) {
            s8 c;
            moby->b23 = 0x80;
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
            c = pvars->b301;
            if (c == 2) {
                pvars->b300 = c;
            } else if (c == 3) {
                pvars->b300 = c;
            }
            moby->bA8 = 0xFF;
            pvars->h108 = 0;
            func_L01_004450F0(moby, 1, 0);
        } else {
            moby->b23 = func_L01_00448070(0x80, 0, pvars->h306 * pvars->f308);
        }
        break;
    }
    switch (moby->state) {
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            func_L21_00339258(moby->wB8, func_00382498(10, 0x10), 1);
            func_003C3A10(moby, 1, 0, 8);
        }
        if (func_0038CB00(&pvars->h306) != 0 || (moby->b60 & 2)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            func_L21_00339258(moby->wB8, func_00382498(10, 0x10), 1);
            func_003C3A10(moby, 2, 0, 8);
        }
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 3, 0, 8);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 3, 0, 8);
        }
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 3, 0, 8);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(0.0036000002f, 0.060000002f, 0.010053097f, 1.0053097f, moby);
            func_003C3A10(moby, 5, 0, 8);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            func_003C3A10(moby, 6, 0, 8);
        }
        break;
    case 14:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                func_003C3A10(moby, 0x19, 6, 8);
            }
            t = func_L01_004395E0(moby);
            if (t >= 6.0f && t <= 10.0f) {
                func_0038CF68(&point, &moby->vD0, 0.13333334f);
                func_L01_0045AA30(moby, &point);
            } else if (func_L01_0044E1B8(11.0f, moby) != 0) {
                func_L01_004450F0(moby, 1, -1);
            }
        }
        break;
    case 15:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                func_003C3A10(moby, 0x1A, 6, 8);
            }
            t = func_L01_004395E0(moby);
            if (t >= 6.0f && t <= 10.0f) {
                func_0038CF68(&point, &moby->vD0, 0.13333334f);
                vec_neg(&point, &point);
                func_L01_0045AA30(moby, &point);
            } else if (func_L01_0044E1B8(11.0f, moby) != 0) {
                func_L01_004450F0(moby, 1, -1);
            }
        }
        break;
    case 16:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                func_003C3A10(moby, 0x14, 0, 8);
                pvars->v230 = D_001D66B0;
                pvars->w240 = 0;
            }
            t = func_L01_004395E0(moby);
            if (9.0f < t && t < 19.0f) {
                func_0038CF68(&point, &moby->vC0, 0.16f);
                vec_neg(&point, &point);
                func_L01_0045AA30(moby, &point);
            }
        }
        break;
    case 17:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 10, 0, 8);
        }
        func_L01_00448890(&moby->fF8, func_0038D160(D_001A71A0[0]->pos.x - moby->pos.x, D_001A71A0[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 10 && func_L01_0044E1B8(12.0f, moby) != 0) {
            func_003C2F58(moby, 3, &point);
            if (pvars->hC4 == 1) {
                vec_sub_ab(&velocity, &pvars->vB0, &point);
                func_0038CF68(&velocity, &velocity, 0.40000004f);
            } else {
                velocity.x = func_0038D098(moby->fF8) * 0.40000004f;
                velocity.y = func_0038D0B0(moby->fF8) * 0.40000004f;
                velocity.z = 0.0f;
            }
            func_L21_003B1118(moby, pvars->wC0, &point, &velocity, 0.0f, pvars->b45);
        }
        if (moby->b60 & 2) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 11, 0, 8);
        }
        func_L01_00448890(&moby->fF8, func_0038D160(D_001A71A0[0]->pos.x - moby->pos.x, D_001A71A0[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 11 && func_L01_0044E1B8(13.0f, moby) != 0) {
            func_003C2F58(moby, 3, &point);
            point.z -= 0.5f;
            if (pvars->hC4 == 1) {
                velocity.x = func_0038D098(func_0038D160(pvars->vB0.x - point.x, pvars->vB0.y - point.y)) * 0.40000004f;
                velocity.y = func_0038D0B0(func_0038D160(pvars->vB0.x - point.x, pvars->vB0.y - point.y)) * 0.40000004f;
                velocity.z = 0.0f;
            } else {
                velocity.x = func_0038D098(moby->fF8) * 0.40000004f;
                velocity.y = func_0038D0B0(moby->fF8) * 0.40000004f;
                velocity.z = 0.0f;
            }
            func_L21_003B1518(moby, pvars->wC0, &point, &velocity, 0.0f, pvars->b45);
        }
        if (moby->b60 & 2) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 19:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 0x1B, 0, 8);
        }
        func_L01_00448890(&moby->fF8, func_0038D160(D_001A71A0[0]->pos.x - moby->pos.x, D_001A71A0[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 0x1B && func_L01_0044E1B8(15.0f, moby) != 0) {
            f32 ang;
            func_003C2F58(moby, 3, &point);
            point.z -= 0.2f;
            if (pvars->hC4 != 1) {
                ang = func_0038D160(D_L21_001DCF40 - point.x, D_L21_001DCF44 - point.y);
            } else {
                ang = moby->fF8;
            }
            func_L21_003B1A00(moby, &point, ang, pvars->b46);
        }
        if (moby->b60 & 2) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 20:
        if (func_L01_004561B8(moby) != 0) {
            pvars->w1C8 &= ~0x10;
            func_L01_0045BD78(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            pvars->f318 = func_L01_00443A18(10.0f, 35.0f) * 0.017453292f;
            pvars->h30C = 0;
            pvars->h306 = 0x96;
            func_003C3A10(moby, 7, 0, 4);
        }
        if (moby->anim == 7 && (moby->b60 & 2)) {
            func_003C3A10(moby, 8, 0, 2);
        } else if (moby->anim == 8) {
            s32 i;
            hit_count = func_L01_004468C8(moby, 4, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
            for (i = 0; i < hit_count; i++) {
                if (D_L21_001EC4C0[i] == (s32)D_001A4BE0.m25C0) {
                    pvars->h30C = 1;
                }
            }
            func_L01_0045A7A8(pvars->f318, moby, &pvars->vB0);
            func_L01_00404A10(func_L21_003A9E88, moby);
            if ((func_0038CB00(&pvars->h306) != 0 || pvars->h30C != 0) && (moby->b60 & 2)) {
                func_003C3A10(moby, 9, 0, 2);
            }
        }
        break;
    case 21:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                pvars->h30C = 0;
                func_003C3A10(moby, 0xF, 0, 8);
            }
            t = func_L01_004395E0(moby);
            if (12.0f < t && t < 18.0f) {
                s32 i;
                hit_count = func_L01_004468C8(moby, 3, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (D_L21_001EC4C0[i] == (s32)D_001A4BE0.m25C0) {
                        pvars->h30C = 1;
                    }
                }
            }
        }
        break;
    case 22:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                pvars->h30C = 0;
                func_003C3A10(moby, 0x10, 0, 8);
            }
            t = func_L01_004395E0(moby);
            if (13.0f < t && t < 16.0f) {
                s32 i;
                hit_count = func_L01_004468C8(moby, 1, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (D_L21_001EC4C0[i] == (s32)D_001A4BE0.m25C0) {
                        pvars->h30C = 1;
                    }
                }
            }
        }
        break;
    case 23:
        {
            s32 i;
            if (func_L01_004561B8(moby) != 0) {
                func_003C3A10(moby, 4, 0, 8);
            }
            for (i = 0; i < 5; i++) {
                f32 ang;
                f32 r;
                f32 sz;
                s32 col;
                s32 life;
                qzero(&velocity);
                col = 0xFF4B2FFF;
                velocity.z = func_003824E0(3.0f, 4.0f) * 0.020000001f;
                ang = func_00382538();
                r = func_003824E0(0.25f, 0.5f);
                point.x = func_0038D098(ang) * r;
                point.y = func_0038D0B0(ang) * r;
                point.z = 0.0f;
                vec_add_ba(&point, &point, &moby->pos);
                life = FRAMES(func_00382498(0x1E, 0x3C));
                sz = func_003824E0(0.1f, 0.3f);
                if (func_00382468(2) != 0) {
                    col = 0xFF4E2BFF;
                }
                func_L01_0046C470(&point, &velocity, col, life, sz, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
            }
        }
        break;
    case 24:
        {
            s32 r;
            if (func_L01_004561B8(moby) != 0) {
                moby->b23 = 0x80;
                if (pvars->f30 <= 0.0f) {
                    func_L21_003392E0(moby->wB8);
                    func_L21_00339258(moby->wB8, 0, 1);
                } else if (pvars->f30 < pvars->h34 * 0.1f) {
                    func_L21_00339258(moby->wB8, 1, 0);
                } else if (func_00382468(5) == 0) {
                    func_L21_00339258(moby->wB8, func_00382498(5, 9), 1);
                }
            }
            r = func_L01_00454370(moby, &pvars->vD0);
            if (pvars->f30 <= 0.0f) {
                func_L01_00448890(&moby->fF8,
                                  func_0038DB00(func_0038D160(D_L21_001DCF40 - moby->pos.x, D_L21_001DCF44 - moby->pos.y), 0.5235988f),
                                  &pvars->v244, pvars->f1A4 * 3.0f, pvars->f1A8 * 3.0f, pvars->f1AC * 3.0f, 0);
            }
            if (r & 1) {
                func_L01_004443E8(moby, 0, 3);
                if (moby->b60 & 2) {
                    moby->f48 = 0.0f;
                }
                func_L01_004450F0(moby, 0x19, -1);
            } else if (r & 2) {
                if (moby->anim != 0) {
                    func_003C3A10(moby, 0, 0, 2);
                }
                func_L01_004450F0(moby, 1, -1);
            }
        }
        break;
    case 25:
        if (func_L21_003393C0(moby->wB8) != 0) {
            moby->w98 = 0;
        }
        if (moby->b60 & 2) {
            moby->f48 = 0.0f;
        }
        break;
    }
    {
        if (moby->state != 0x18 && moby->state != 0x19) {
            if (D_00142660.w8 * 0.1f <= D_L21_001E1030 - D_001A4BE0.w2850 && moby->b94 != 0x17 && moby->state != 0x17) {
                func_L21_00339258(moby->wB8, func_00382498(0x11, 0x12), 1);
                D_L21_001E1030 = D_001A4BE0.w2850;
            } else if (D_001A4BE0.w2850 < D_00142660.w8 * 0.1f && moby->b94 != 0x17 && moby->state != 0x17) {
                func_L21_00339258(moby->wB8, 4, 0);
            }
        }
    }
    if (pvars->b300 == 3) {
        func_L21_00339190(moby, &start_position, moby->state == 0x18);
    }
}
/* localdecomp:end func_L21_003A8050 */

/* localdecomp:start func_L21_003A97E8 */
extern u8 D_001426E0[];
extern void func_0039EF28(void);
extern void func_003C3A10(void *, s32, s32, s32);
void func_L01_004450F0(void *, s32, s32);

/* On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health
   by the percentage for the current fight phase and enters state 1. Returns 1 if it did so. */
s32 func_L21_003A97E8(u8 *moby) {
    u8 *pvars;
    s32 i;
    u8 *health_percent;

    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(s16 *)(pvars + 0x108) = 0;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    pvars[0xE0] = 0x18;
    pvars[0x118] = 0xFF;
    pvars[0xE1] = 0x15;
    pvars[0xE2] = 0x17;
    pvars[0xE6] = 0x18;
    *(f32 *)(pvars + 0x10C) = 0.15f;
    pvars[0x147] = 1;
    *(f32 *)(pvars + 0xEC) = 0.3f;
    *(f32 *)(pvars + 0xF0) = 0.0200000014f;
    *(f32 *)(pvars + 0xF4) = 0.0100000007f;
    *(f32 *)(pvars + 0xF8) = 0.014f;
    *(f32 *)(pvars + 0xFC) = 0.00080000004f;
    pvars[0x14B] = 0xFF;
    *(f32 *)(pvars + 0x100) = 0.5f;
    *(f32 *)(pvars + 0x104) = 0.5f;
    pvars[0x148] = 0;
    pvars[0x149] = 0;
    pvars[0x14A] = 0;
    pvars[0x142] = 0;
    pvars[0x143] = 0;
    *(f32 *)(pvars + 0x110) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x180) = 1.0f;
    *(f32 *)(pvars + 0x190) = 0.1f;
    *(f32 *)(pvars + 0x12C) = 0.2f;
    *(f32 *)(pvars + 0x194) = 0.2f;
    *(f32 *)(pvars + 0x128) = 0.01f;
    *(f32 *)(pvars + 0x17C) = 0.5f;
    *(f32 *)(pvars + 0x198) = 2.0f;
    *(f32 *)(pvars + 0x19C) = 2.0f;
    *(f32 *)(pvars + 0x1A0) = 1.30899692f;
    *(f32 *)(pvars + 0x1C0) = 3.14159274f;
    *(f32 *)(pvars + 0x1BC) = 0.00392f;
    *(f32 *)(pvars + 0x1C4) = 0.5f;
    *(f32 *)(pvars + 0x40) = 1.2f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;

    if (D_001426E0[0xD5] == 0) {
        D_001426E0[0xD5] |= 1;
        func_0039EF28();
    }
    i = 0;
    health_percent = pvars + 0x310;
    for (; i < 8; i++) {
        if ((u32)i < 8 && ((D_001426E0[0xD5] >> i) & 1)) {
            *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) * ((f32)health_percent[i] * 0.01f);
            *(s16 *)(pvars + 0x34) = *(f32 *)(pvars + 0x30);
            break;
        }
    }
    if (*(s16 *)(pvars + 0x34) == 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        *(s16 *)(pvars + 0x34) = 300;
        *(f32 *)(pvars + 0x30) = 300.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 2;
    }
    if (pvars[0x45] == 0) {
        pvars[0x45] = 3;
    }
    if (pvars[0x46] == 0) {
        pvars[0x46] = 5;
    }
    pvars[0x58] = 0x28;
    pvars[0x5A] = 0x60;
    pvars[0x300] = 3;
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    func_L01_004450F0(moby, 1, 0);
    return 1;
}
/* localdecomp:end func_L21_003A97E8 */

/* localdecomp:start func_L21_003A9B20 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003A80D0.c */


extern u8 D_1426E0[];
extern u8 D_L21_001E1700[];
extern f32 D_L21_001DCF40;
extern f32 D_L21_001DCF50;

extern void func_0039EF28(void);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern T_003A80D0 *func_L01_00447490(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);

/* Boss upkeep: advances the fight phase flags on a fresh start, limits incoming damage so health
   cannot fall far below the phase floor, may switch to state 14 or 15 when hit in state 13
   (probably a dodge), and looks for a target. */
void func_L21_003A9B20(void *moby_arg) {
    u8 *moby = moby_arg;
    S_003A80D0 *pvars;
    T_003A80D0 *damage;
    s32 i;
    f32 d;
    f32 k;

    pvars = *(S_003A80D0 **)(moby + 0x68);
    if ((*(unsigned long *)(moby + 0x90) & 0xFFFF00FF00000000UL) == 0) {
        for (i = 0; i < 7; i++) {
            if ((u32)i < 8 && ((D_1426E0[0xD5] >> i) & 1)) {
                u32 j;
                D_1426E0[0xD5] &= ~(1 << i);
                func_0039EF28();
                j = i + 1;
                if (j < 8) {
                    D_1426E0[0xD5] |= 1 << j;
                }
                func_0039EF28();
                break;
            }
        }
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L21_001E1700, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    damage = func_L01_00447490(moby, -1, 0);
    if (damage != 0) {
        f32 health = pvars->f30;
        f32 health_left = health - damage->amount;
        f32 health_floor = (f32)(pvars->h34 * pvars->h304) * 0.01f;
        if (health_left < health_floor) {
            damage->amount = (health - health_floor) + 1.0f;
        }
    }
    if (moby[0x20] == 0xD && damage != 0) {
        if (func_00382468(4) == 0) {
            moby[0xA8] = 0xFF;
            func_L01_004450F0(moby, func_00382498(14, 15), -1);
        }
    }
    if (moby[0x20] != 0x17) {
        if (pvars->h30E != 0) {
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
        } else {
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
        }
    }
    if (pvars->f30 <= 0.0f) {
        pvars->bE1 = 0x15;
        pvars->bE2 = 0x17;
    }
    if (moby[0x20] != 0x17 || pvars->f30 <= 0.0f) {
        func_L01_00452FB0(moby, pvars->bD0, 0, 0, 0);
    }
    if (damage != 0 && damage->w20 != 0 && pvars->h30E == 0) {
        pvars->h30E = 75;
    } else {
        func_0038CB00(&pvars->h30E);
    }
    if ((*(unsigned long *)(moby + 0x30) & 0x104100000000UL) == 0x4100000000UL && *(s32 *)(moby + 0x98) == 0) {
    } else {
        if (0.0f < pvars->f30) {
            func_L01_00456BD0(moby, 3);
        }
    }
    func_L01_00456C98(moby, -1, &D_L21_001DCF40, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) += 1;
    }
    func_L01_00451DF8(moby, pvars->b280, 5, 1, 2.5f);
}
/* localdecomp:end func_L21_003A9B20 */

/* localdecomp:start func_L21_003A9E88 */
#include "vu0.h"

typedef int u128_003A9E88 __attribute__((mode(TI)));

typedef struct {
    u128_003A9E88 m[4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54;
    f32 x58;
    s32 x5C, x60;
    f32 x64, x68, x6C;
    long x70, x78, x80, x88;
} S_003A9E88;

extern long func_00389598(s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback: draws a textured square 1.8 units from the moby's position in each direction,
   at the height of joint 0 and turned toward it. */
void func_L21_003A9E88(u8 *moby) {
    S_003A9E88 quad;
    f32 joint_position[4] __attribute__((aligned(16)));
    f32 center[4] __attribute__((aligned(16)));
    f32 corners[4][4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    s32 i;
    s32 degrees;
    f32 *corner;

    quad.x78 = func_00389598(0x65);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0xFF00000048L;
    quad.x70 = 0;
    quad.x58 = 1.0f;
    quad.x64 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.c4C = 0xFFFF20FF;
    quad.c48 = 0xFFFF20FF;
    quad.c44 = 0xFFFF20FF;
    quad.c40 = 0xFFFF20FF;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x5C = 0;
    quad.x60 = 0;
    func_003C2F58(moby, 0, joint_position);
    *(u128_003A9E88 *)center = *(u128_003A9E88 *)(moby + 0x10);
    center[2] = joint_position[2];
    corner = corners[0];
    degrees = 0;
    for (i = 0; i < 4; i++) {
        offset[0] = func_0038D098(func_0038DAB8(func_0038D160(joint_position[0] - *(f32 *)(moby + 0x10), joint_position[1] - *(f32 *)(moby + 0x14)), (f32)degrees * 0.0174532924f)) * 1.8f;
        offset[1] = func_0038D0B0(func_0038DAB8(func_0038D160(joint_position[0] - *(f32 *)(moby + 0x10), joint_position[1] - *(f32 *)(moby + 0x14)), (f32)degrees * 0.0174532924f)) * 1.8f;
        offset[2] = 0.0f;
        vec_add_ab(corner, center, offset);
        corner += 4;
        degrees += 90;
    }
    quad.m[0] = *(u128_003A9E88 *)corners[0];
    quad.m[2] = *(u128_003A9E88 *)corners[1];
    quad.m[3] = *(u128_003A9E88 *)corners[2];
    quad.m[1] = *(u128_003A9E88 *)corners[3];
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L21_003A9E88 */
