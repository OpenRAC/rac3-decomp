#include "common.h"

/* localdecomp:start func_L22_003B3228 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B3228;
typedef struct { u8 pad0[0x10]; u8 b10; } A_003B3228;
typedef struct { u8 pad0[0x48]; A_003B3228 *p48; u8 pad4C[8]; A_003B3228 *p54; A_003B3228 *p58; } C_003B3228;

typedef struct M_003B3228 {
    u8 pad0[0x10];
    V4_003B3228 pos;
    u8 state;
    u8 pad21[3];
    C_003B3228 *cls;
    u8 pad28[0x1A];
    u8 anim;
    u8 anim2;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct P_003B3228 *pvars;
    u8 pad6C[0x28];
    u8 prev;
    u8 b95;
    u16 state_frames;
    u8 pad98[0x12];
    s16 oclass;
    u8 padAC[6];
    u16 uid;
    u8 padB4[0xC];
    V4_003B3228 forward;
    u8 padD0[0x28];
    f32 yaw;
} __attribute__((aligned(16))) M_003B3228;

typedef struct P_003B3228 {
    u8 pad0[0x3E];
    u8 b3E;
    u8 pad3F[0x20];
    u8 b5F;
    u8 pad60[0x1C0];
    V4_003B3228 target_pos;
    M_003B3228 *target_moby;
    s16 h234;
    u8 pad236[0x152];
    s32 w388;
    u8 pad38C[0x10];
    s32 w39C;
    u8 pad3A0[0xA0];
    s32 w440;
    f32 f444;
    f32 f448;
    u8 pad44C[4];
    s32 w450;
    s32 w454;
    s32 w458;
    s32 w45C;
    s32 w460;
    u8 pad464[4];
    s32 w468;
    u8 pad46C[4];
    s32 w470;
    s32 w474;
    u8 pad478[4];
    M_003B3228 *m47C;
    s32 w480;
    s32 w484;
    u8 pad488[8];
    s32 w490;
    s32 w494;
    s32 phrase_index;
    s32 phrase_frame;
    s32 w4A0;
    s32 retry_count;
    s32 w4A8;
    s32 text_id;
    s32 w4B0;
    s32 w4B4;
    s32 w4B8;
    s32 w4BC;
    s32 phrase_ids[8];
    u8 pad4E0[8];
    f32 f4E8;
    u8 pad4EC[0x24];
    V4_003B3228 v510;
    u8 pad520[8];
    f32 f528;
    u8 pad52C[8];
    s32 w534;
    s32 w538;
} P_003B3228;

typedef struct {
    s32 w0;
    s32 buttons[16];
    s32 starts[16];
    s32 durations[16];
    s32 wC4;
    s32 wC8[16];
    s32 w108[16];
    s32 w148[16];
} S_003B3228;
typedef struct { s32 v[16]; } L_003B3228;

typedef struct { u8 pad0[0x30]; V4_003B3228 v30; u8 pad40[0x40]; } R_003B3228;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 y84;
    u8 pad88[0xEC];
    f32 f174;
    u8 pad178[0xA90];
    s32 wC08;
    u8 padC0C[0x19B4];
    M_003B3228 *m25C0;
    s32 w25C4;
    u8 pad25C8[0x240];
    M_003B3228 *m2808;
} H_003B3228;
extern H_003B3228 D_001A4BE0_003B3228;
extern V4_003B3228 D_001A4C60;
typedef struct { u8 pad0[0x2AC]; u16 h2AC; u8 pad2AE[6]; s32 w2B4; } G_003B3228;
extern G_003B3228 D_001A7E18;
extern u8 D_001BBE90[];
extern s32 D_001CCFD0[];
extern s32 D_L22_002E79F0[];
extern S_003B3228 D_L22_002BA430[];
extern s32 D_L22_001E1FC0[2];
extern s32 D_L22_001E2000[2];
extern s32 D_L22_001E2040[2];
extern s32 D_L22_001DE528[2];
extern s32 D_001D545C_003B3228;
__asm__(".extern D_001D545C_003B3228, 16");
extern u8 *D_001D52FC_003B3228;
__asm__(".extern D_001D52FC_003B3228, 16");
extern M_003B3228 *D_001A71A0_003B3228;
__asm__(".extern D_001A71A0_003B3228, 16");
extern s32 D_001D6694;
__asm__(".extern D_001D6694, 16");
extern u8 *D_L22_001DFD9C;
__asm__(".extern D_L22_001DFD9C, 16");
extern R_003B3228 *D_L22_001DFE80;
__asm__(".extern D_L22_001DFE80, 16");
extern s32 D_L22_001E1FB8;
__asm__(".extern D_L22_001E1FB8, 16");
extern s32 D_L22_001E2080;
__asm__(".extern D_L22_001E2080, 16");
extern s32 D_L22_001E2084;
__asm__(".extern D_L22_001E2084, 16");
extern f32 D_L22_001E0F24;
__asm__(".extern D_L22_001E0F24, 16");
extern s32 D_L22_001E0F20;
__asm__(".extern D_L22_001E0F20, 16");

extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038CAD0(s32 *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003A52A0(s32, s32, M_003B3228 *);
extern void func_003C2EC0(M_003B3228 *, s32, void *);
extern void func_003C3A10(M_003B3228 *, s32, s32, s32);
extern f32 func_003C3D30(f32, void *, s32, s32);
extern void func_003C4098(f32, void *, void *, void *);
extern void func_003C41A0(void *, f32, f32, f32, f32, void *);
extern void func_L01_00315900(M_003B3228 *, s32, void *);
extern void func_L01_004028B0_003B3228(M_003B3228 *);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_00404808(void *, M_003B3228 *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_0041A6E0(void);
extern f32 func_L01_004395E0(M_003B3228 *);
extern void func_L01_00444F38(M_003B3228 *, s32, s32, s32, s32);
extern void func_L01_004450F0(M_003B3228 *, s32, s32);
extern s32 func_L01_00446058(M_003B3228 *, s32, s32);
extern void func_L01_004468C8(f32, f32, f32, M_003B3228 *, s32, s32, s32, s32, s32);
extern s32 func_L01_0044E1B8(f32, M_003B3228 *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00454370(M_003B3228 *, void *);
extern s32 func_L01_004561B8(M_003B3228 *);
extern s32 func_L01_004561E0(M_003B3228 *);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_0045A748(M_003B3228 *, void *);
extern void func_L01_0045A7A8(f32, M_003B3228 *, void *);
extern void func_L01_0045A9F0(M_003B3228 *);
extern s32 func_L01_0045AA10(f32, M_003B3228 *);
extern void func_L01_0045AA30(M_003B3228 *, void *);
extern void func_L01_0045BD10(f32, M_003B3228 *);
extern void func_L01_0045BD78(f32, f32, f32, f32, M_003B3228 *);
extern s32 func_L01_0045BDE8(M_003B3228 *, s32);
extern void func_L01_0050FB40(f32, s32, s32);
extern s32 func_L01_00511A98(void);
extern void func_L02_003A5010_003B3228(M_003B3228 *);
extern f32 func_L05_00441508(f32, f32, f32);
extern s32 func_L22_003B5EF8(u8 *);
extern void func_L22_003B6B90(M_003B3228 *);
extern s32 func_L22_003B6D30(M_003B3228 *, M_003B3228 *);
extern void func_L22_003B6EE8(M_003B3228 *, s32);
extern void func_L22_003B7150(void);
extern s32 func_L22_003B71D0(M_003B3228 *, M_003B3228 *);
extern void func_L22_003B8100(M_003B3228 *);
extern void func_L22_003B83A0(M_003B3228 *);
extern void func_L22_0041FCC8(s32, s32);
extern void func_L01_005003D0_003B3228(s32, s32);


/* Update function of a creature (probably a Tyhrranoid) that the disguised hero can talk to. It
   runs the creature's walking, jumping and attacking states and, from state 18 on, the
   conversation in which the player presses a timed sequence of buttons; finishing every phrase
   counts the creature in the level's kill table and fires its linked trigger. */
void func_L22_003B3228(M_003B3228 *moby) {
    P_003B3228 *pvars = moby->pvars;
    V4_003B3228 vecs[7];
    s32 frame;

    if (func_L22_003B5EF8((u8 *)moby) != 0) {
        func_L01_004028B0_003B3228(moby);
        return;
    }
    if (D_001D545C_003B3228 == 0x16 && pvars->w538 == 0) {
        func_L01_00446058(moby, 0x1BA0, 0x1A4E);
        pvars->w538 = 1;
    }
    if (pvars->w460 == 0 && pvars->h234 == 1) {
        M_003B3228 *o = D_001A71A0_003B3228;
        if (o != 0 && (o->oclass == 0x173B || o->oclass == 0x1A4E)) {
            pvars->h234 = 0;
        }
    }
    switch (moby->b95) {
    case 0:
        if (func_L01_00456250(D_L22_001DFD9C + (pvars->w470 << 8)) != 0) {
            func_L01_004450F0(moby, 4, 1);
            if (moby->anim2 != 0) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
            }
        }
        break;
    case 1:
        if (func_L01_004561E0(moby) != 0 && pvars->w458 == 0) {
            pvars->w458 = (func_00382498(0, 20) * 5 + 2) / 6;
        }
        if (pvars->h234 == 1 && func_0038CAD0(&pvars->w458) != 0 && D_001D545C_003B3228 != 0x16) {
            if (moby->anim2 != 4) {
                func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 8);
            }
            func_L01_004450F0(moby, 8, 3);
            if (pvars->w474 != -1) {
                func_L01_004450F0(moby, 5, -1);
            }
        } else if (pvars->w45C != 0 && func_0038CAD0(&pvars->w458) != 0) {
            func_L01_004450F0(moby, moby->state, 2);
            pvars->w45C = 0;
            if (pvars->w450 < 0xFA) {
                pvars->w450 = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        {
            s32 may_talk = 1;
            if (pvars->w534 != -1 && D_001D545C_003B3228 == 0x16) {
                if (*(s32 *)(*(u8 **)(D_L22_001DFD9C + (pvars->w534 << 8) + 0x68) + 0x130) != 0) {
                    may_talk = 0;
                }
            }
            if (func_L22_003B6D30(moby, pvars->target_moby) != 0 && may_talk) {
                if (D_001D545C_003B3228 == 0x16) {
                    func_L01_0041A6E0();
                }
                func_L01_004450F0(moby, 0x12, 5);
            }
        }
        break;
    case 2:
        if (pvars->h234 == 1) {
            if (moby->anim2 != 4) {
                func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 8);
            }
            func_L01_004450F0(moby, 8, 3);
        } else if (pvars->w450 == 0) {
            func_L01_004450F0(moby, moby->state, 1);
        }
        if (func_L22_003B6D30(moby, pvars->target_moby) != 0) {
            if (D_001D545C_003B3228 == 0x16) {
                func_L01_0041A6E0();
            }
            func_L01_004450F0(moby, 0x12, 5);
        }
        break;
    case 3:
        if (pvars->h234 != 1 && func_L01_004561E0(moby) == 0) {
            func_L01_004450F0(moby, 0x10, 2);
            if (moby->anim2 != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            pvars->w450 = (func_00382498(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 4:
        {
            s32 r = func_L01_00454370(moby, (u8 *)pvars + 0x160);
            if (r & 1) {
                func_L02_003A5010_003B3228(moby);
                func_L01_00315900(moby, 0, func_L01_004028B0_003B3228);
                return;
            }
            if (r & 2) {
                if (pvars->h234 == 1) {
                    func_L01_004450F0(moby, 8, 3);
                } else {
                    func_L01_004450F0(moby, 7, 2);
                    pvars->w450 = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 5:
            {
            if (pvars->h234 == 1 || D_001A4BE0_003B3228.m25C0 == 0
                || (D_001A4BE0_003B3228.m25C0->oclass != 0x173B && D_001A4BE0_003B3228.m25C0->oclass != 0x1A4E)
                || (D_001A4BE0_003B3228.w25C4 == 0x52 && moby->state >= 0x15)) {
                func_L01_004450F0(moby, 0x1D, -1);
            }
        }
        pvars->w39C = pvars->w388;
        func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
        break;
    }
    /* moby->state is the fine-grained behavior; the switch above handles what each whole state
       group (moby->b95) does every frame. Group 5 is the conversation. */
    switch (moby->state) {
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->prev == 0x1D) {
                if (moby->anim2 != 2) {
                    func_003C3A10(moby, 2, 0, 8);
                }
            } else if (moby->anim2 != 0) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
            }
        }
        func_L01_0045AA10(moby->yaw, moby);
        if (moby->anim == moby->anim2 && (moby->b60 & 2)) {
                {
                if (pvars->target_moby != 0 && (D_001A4BE0_003B3228.m25C0 == 0
                    || (D_001A4BE0_003B3228.m25C0->oclass != 0x173B && D_001A4BE0_003B3228.m25C0->oclass != 0x1A4E))) {
                    s32 x;
                    func_00382468(2);
                    x = func_00382468(2) ? 1 : 2;
                    func_003C3A10(moby, x, 0, (func_00382498(6, 12) * 5 + 2) / 6);
                } else if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                }
            }
        }
        break;
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 5) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f && t < 10.0f) {
                func_0038CF68(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t > 2.0f) {
                func_003C41A0(&vecs[0].z, pvars->f4E8 + 1.2f, 0.112500004f, 0.1875f, 0.075f, &pvars->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
                func_L01_0045BD10(func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y), moby);
            }
        }
        if (moby->b60 & 2) {
            pvars->w440 = 0;
            func_L01_004450F0(moby, 3, -1);
            if (moby->anim2 != 8) {
                func_003C3A10(moby, 8, 0, 0);
            }
        }
        break;
    case 3:
        {
            f32 t = func_L01_004395E0(moby);
            if (t < 22.0f) {
                func_0038CF68(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 15.0f) {
                func_L01_0045BD10(func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y), moby);
                func_003C41A0(&vecs[0].z, func_003C3D30(0.5f, &moby->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &pvars->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
            }
            if (moby->b60 & 2) {
                pvars->w440 = 0;
                func_L01_004450F0(moby, 8, -1);
                if (moby->anim2 != 4) {
                    func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 7);
                }
            }
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
        }
        func_L01_0045BD78(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
        if (func_L01_0045BDE8(moby, pvars->w474) != 0 || func_0038CF38(&moby->pos, &pvars->target_pos) < 6.0f) {
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        {
            V4_003B3228 *target_pos;
            if (func_L01_004561B8(moby) != 0) {
                func_L01_0045BD78(0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f, moby);
            }
            target_pos = &pvars->target_pos;
            func_L01_0045A7A8(pvars->f448, moby, target_pos);
            if (func_0038CF38(&moby->pos, target_pos) < 1.85f) {
                if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.34906584f) {
                    func_L01_004450F0(moby, 0xA, -1);
                    if (moby->anim2 != 5) {
                        func_003C3A10(moby, 5, 1, 3);
                    }
                }
            }
        }
        break;
    case 10:
        if (func_L01_004561E0(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 5) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f && t < 10.0f) {
                func_0038CF68(&vecs[2], &moby->forward, 0.09375f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t > 5.0f) {
                vecs[2] = moby->pos;
                if (pvars->b5F != 0) {
                    func_L01_004468C8(0.5f, 1.0f, 0.75f, moby, 1, 0x10000, 0, 1, 0);
                } else {
                    func_L01_004468C8(0.5f, 1.0f, 0.75f, moby, 1, 1, 0, 1, 0);
                }
                func_003C41A0(&vecs[0].z, pvars->f4E8 + 0.6f, 0.112500004f, 0.1875f, 0.075f, &pvars->w440);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
            } else {
                func_L01_0045AA10(moby->yaw, moby);
            }
        } else {
            func_L01_0045AA10(moby->yaw, moby);
        }
        if (moby->b60 & 2) {
            pvars->w440 = 0;
                {
                if (D_001A4BE0_003B3228.m2808 == moby) {
                    func_L01_004450F0(moby, 0xC, -1);
                    if (moby->anim2 != 6) {
                        func_003C3A10(moby, 6, 0, 0);
                    }
                } else {
                    func_L01_004450F0(moby, 0xB, -1);
                    if (moby->anim2 != 8) {
                        func_003C3A10(moby, 8, 0, 0);
                    }
                }
            }
        }
        break;
    case 11:
        {
            f32 t;
            if (func_L01_004561B8(moby) != 0) {
                pvars->f444 = 0.083333336f;
            }
            t = func_L01_004395E0(moby);
            if (t > 15.0f) {
                pvars->f444 -= 0.004f;
            }
            if (t < 22.0f) {
                func_0038CF68(&vecs[2], &moby->forward, pvars->f444);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 15.0f) {
                func_003C41A0(&vecs[0].z, func_003C3D30(0.5f, &moby->pos, 0, 0), 0.060000002f, 0.50000006f, 0.060000002f, &pvars->w440);
            }
            if (t < 22.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
            } else {
                func_L01_0045AA10(moby->yaw, moby);
            }
            if (moby->b60 & 2) {
                pvars->w440 = 0;
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->anim2 != 1) {
                    func_003C3A10(moby, 1, 8, 7);
                }
            }
        }
        break;
    case 12:
        {
            f32 t = func_L01_004395E0(moby);
            if (t < 7.0f) {
                func_0038CF68(&vecs[2], &moby->forward, 0.0f);
                vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
            }
            if (t < 7.0f) {
                func_003C41A0(&vecs[0].z, func_003C3D30(0.5f, &moby->pos, 0, 0), 0.028571429f, 0.12857144f, 0.057142857f, &pvars->w440);
            }
            if (t < 7.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
            } else {
                func_L01_0045AA10(moby->yaw, moby);
            }
            if (func_L01_0044E1B8(10.0f, moby) != 0) {
                pvars->w440 = 0;
                func_L01_004450F0(moby, 0xE, -1);
                if (moby->anim2 != 7) {
                    func_003C3A10(moby, 7, 1, 3);
                }
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f4E8 = moby->pos.z;
        }
        if (moby->anim == 7) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f) {
                if (t < 18.0f) {
                    func_0038CF68(&vecs[2], &moby->forward, -0.084375f);
                    vec_add_ba(&vecs[0], &moby->pos, &vecs[2]);
                }
            }
            if (t > 2.0f && t < 12.0f) {
                func_003C41A0(&vecs[0].z, pvars->f4E8 + 1.0f, 0.1f, 0.2f, 0.1f, &pvars->w440);
            }
            if (t == 12.0f) {
                pvars->w440 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003C41A0(&vecs[0].z, func_003C3D30(0.5f, &moby->pos, 0, 0), 0.027777778f, 0.33333334f, 0.25f, &pvars->w440);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&vecs[1], &vecs[0], &moby->pos);
                func_L01_0045AA30(moby, &vecs[1]);
            } else {
                func_L01_0045AA10(moby->yaw, moby);
            }
            if (moby->b60 & 2) {
                if (func_00382468(10) == 0) {
                    if (moby->anim2 != 0xD) {
                        func_003C3A10(moby, 0xD, 0, 7);
                    }
                    func_L01_004450F0(moby, 0xF, -1);
                } else {
                    func_L01_004450F0(moby, 8, -1);
                    if (moby->anim2 != 4) {
                        func_003C3A10(moby, 4, 0, 5);
                    }
                }
            }
        }
        break;
    case 15:
        func_L01_0045AA10(moby->yaw, moby);
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 8, -1);
            if (moby->anim2 != 4) {
                func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 5);
            }
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) {
            pvars->w458 = 0;
        }
        func_L01_0045AA10(moby->yaw, moby);
        if (moby->anim == 1) {
            f32 f;
            func_003C2EC0(moby, 0, &vecs[3]);
            f = func_0038D160(vecs[5].x, vecs[5].y);
            if (func_0038DBA0(f, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                pvars->w458 = moby->state_frames + 5;
            }
                {
                if ((pvars->w458 != 0 && moby->state_frames == pvars->w458) || D_001A4BE0_003B3228.f174 > 0.040000003f) {
                    if (moby->anim2 != 4) {
                        func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 5);
                    }
                    func_L01_004450F0(moby, 8, -1);
                }
            }
        }
        if (moby->b60 & 2) {
            if (moby->anim2 != 2) {
                func_003C3A10(moby, 2, 0, 5);
            }
            func_L01_004450F0(moby, 0x10, -1);
        }
    /* Case 13 has no break and runs into this one. */
    case 16:
        if (func_L01_004561B8(moby) != 0) {
            pvars->w458 = 0;
        }
        func_L01_0045AA10(moby->yaw, moby);
        if (moby->anim == 2) {
            f32 f;
            func_003C2EC0(moby, 0, &vecs[0]);
            f = func_0038D160(vecs[2].x, vecs[2].y);
            if (func_0038DBA0(f, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                pvars->w458 = moby->state_frames + 5;
            }
                {
                if (pvars->h234 == 1 && ((pvars->w458 != 0 && moby->state_frames == pvars->w458) || D_001A4BE0_003B3228.f174 > 0.040000003f)) {
                    if (moby->anim2 != 4) {
                        func_003C3A10(moby, 4, func_00382468(moby->cls->p58->b10), 5);
                    }
                    func_L01_004450F0(moby, 8, -1);
                }
            }
        }
        if (moby->b60 & 2) {
            if (moby->anim2 != 0) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
            }
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 18:
        {
            f32 f;
            if (func_L01_004561B8(moby) != 0) {
                pvars->w454 = func_00382498(0x19, 0x2A);
            }
            f = func_0038D160(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y);
            func_L01_0045AA10(func_0038D160(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y), moby);
            if (func_0038DBA0(f, moby->yaw > 0.08726646f ? 1.0f : 0.0f) != 0.0f) {
                if (moby->anim2 != 3) {
                    func_003C3A10(moby, 3, func_00382468(moby->cls->p54->b10), 8);
                }
            } else if (moby->anim2 != 0) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
            }
            if (func_0038CAD0(&pvars->w454) != 0) {
                func_L01_004450F0(moby, 0x13, -1);
            }
        }
        break;
    case 19:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->anim2 != 0x17) {
                func_003C3A10(moby, 0x17, 0, 8);
            }
            moby->f48 = func_003824E0(0.8f, 1.2f);
        }
        func_L01_0045AA10(func_0038D160(pvars->target_moby->pos.x - moby->pos.x, pvars->target_moby->pos.y - moby->pos.y), moby);
        if (pvars->phrase_ids[0] > 0 && pvars->w4A0 == 0) {
            if (moby->anim2 == 0x17 && moby->anim == moby->anim2 && (moby->b60 & 2)) {
                func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
                func_L22_003B6EE8(moby, 1);
                func_L01_004450F0(moby, 0x14, -1);
            }
        } else if (moby->anim2 == 0x17 && moby->anim == moby->anim2 && (moby->b60 & 2)) {
            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
            func_L01_004450F0(moby, 4, 1);
        }
        break;
    /* Waiting to start: the creature walks to the first cuboid of the meeting. Triangle leaves;
       cross starts once both sides are in place. */
    case 20:
        {
            s32 ready_count;
            u32 v;
            vecs[0] = D_L22_001DFE80[pvars->w4B4].v30;
            ready_count = 1;
            vecs[1] = D_L22_001DFE80[pvars->w4B8].v30;
            if ((D_001A7E18.w2B4 & (ready_count << D_001D545C_003B3228)) == 0) {
                func_L01_0041A5B0(0xB96, 0x39);
            }
            {
                f32 off = D_L22_001E0F24 * -80.0f + 0.5f;
                f32 z = 0.0f;
                if (D_L22_001E0F20 != 0) {
                    off = off + z;
                } else {
                    off = off + z;
                }
                func_L22_0041FCC8(off, 1);
            }
            if (func_L01_004561B8(moby) != 0) {
                pvars->text_id = 0;
                pvars->retry_count = 0;
                break;
            }
            ready_count = 0;
            if (moby->anim2 == 0x17) {
                if (moby->anim == moby->anim2 && (moby->b60 & 2)) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
                }
            } else if (func_L01_0040E570(&vecs[0], &moby->pos) < 0.1f) {
                R_003B3228 *r = D_L22_001DFE80;
                f32 f;
                vecs[2] = r[pvars->w4B4].v30;
                vecs[3] = r[pvars->w4B8].v30;
                vecs[4] = r[pvars->w4BC].v30;
                f = func_0038D160(vecs[3].x - vecs[2].x, vecs[3].y - vecs[2].y);
                f = func_L05_00441508(f, func_0038D160(vecs[4].x - vecs[2].x, vecs[4].y - vecs[2].y), 0.25f);
                if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
                }
                func_L01_0045AA10(f, moby);
                ready_count = 1;
            } else {
                if (moby->anim2 != 3) {
                    func_003C3A10(moby, 3, func_00382468(moby->cls->p54->b10), 7);
                }
                func_L01_0045A748(moby, &vecs[0]);
            }
                {
                if (D_001A4BE0_003B3228.w25C4 == 0x58) {
                    ready_count++;
                } else if (func_L01_00511A98() == 2) {
                    func_L01_005003D0_003B3228(0x58, 1);
                }
            }
            v = *(u32 *)(D_001D52FC_003B3228 + 0x1A0);
            if (v & 0x10) {
                D_001A7E18.h2AC = 0xFFFF;
                func_L01_0041A6E0();
                func_L01_004450F0(moby, 0x1D, -1);
            } else if ((v & 0x40) && ready_count >= 2) {
                D_001A7E18.h2AC = 0xFFFF;
                func_L01_0041A6E0();
                pvars->phrase_index = 0;
                func_L01_004450F0(moby, 0x15, -1);
            }
        }
        break;
    /* The player's turn: the buttons held are recorded note by note and compared with the
       phrase's pattern. */
    case 21:
        {
            S_003B3228 *s = &D_L22_002BA430[pvars->phrase_ids[pvars->phrase_index]];
            if (func_L01_004561B8(moby) != 0) {
                vecs[0] = D_L22_001DFE80[pvars->w4BC].v30;
                vecs[3] = moby->pos;
                vecs[4] = D_001A4C60;
                func_003C4098(0.75f, &vecs[2], &vecs[3], &vecs[4]);
                vecs[2].z += 0.25f;
                qzero(&vecs[1]);
                vecs[1].y = -func_0038D160(func_0038CF38(&vecs[0], &vecs[2]), vecs[2].z - vecs[0].z);
                vecs[1].z = func_0038D160(vecs[2].x - vecs[0].x, vecs[2].y - vecs[0].y);
                func_L01_003EB350(0, &vecs[0]);
                func_L01_003EB3C0(0, &vecs[1]);
                pvars->w490 = 0;
                pvars->phrase_frame = -100;
                pvars->w484 = 1;
                D_L22_001E2084 = -1;
                D_L22_001E1FB8 = -1;
                D_L22_001E2080 = -1;
                func_L22_003B8100(moby);
            }
            if (++pvars->phrase_frame >= -24) {
                s32 r = func_L22_003B71D0(moby, pvars->target_moby);
                s32 nw = r;
                s32 k;
                if (r >= 0 && D_L22_001E2080 <= 0 && D_L22_001E1FB8 >= 0) {
                    if (pvars->phrase_frame < D_L22_001E2000[D_L22_001E1FB8] + 8) {
                        s32 t = D_L22_001E2080;
                        nw = t;
                    }
                }
                if (nw != D_L22_001E2080) {
                    if (nw > 0) {
                        s32 i = D_L22_001E1FB8 + 1;
                        pvars->w480 = 1;
                        D_L22_001E1FC0[i] = pvars->phrase_frame;
                        D_L22_001E2000[i] = pvars->phrase_frame;
                        D_L22_001E2040[i] = nw;
                        D_L22_001E1FB8 = i;
                        if (s->durations[i] == 0) {
                            if (nw == s->buttons[i]) {
                                func_003A52A0(D_L22_001DE528[nw - 1], 0, moby);
                            }
                        }
                    } else if (s->durations[D_L22_001E1FB8] > 0) {
                        if (D_L22_001E2080 > 0) {
                            func_003A52A0(D_L22_001DE528[D_L22_001E2080 - 1], 0, moby);
                        }
                    }
                    D_L22_001E2080 = nw;
                } else if (nw > 0 && s->durations[D_L22_001E1FB8] != 0) {
                    D_L22_001E2000[D_L22_001E1FB8] = pvars->phrase_frame;
                }
                k = 0;
                if (s->buttons[0] > 0) {
                    do {
                        if (D_L22_001E1FB8 < k) {
                            D_L22_001E2084 = (s->starts[k] < pvars->phrase_frame - 10) ? k : D_L22_001E2084;
                        } else {
                            s32 c0 = D_L22_001E1FC0[k];
                            s32 t2 = D_L22_001E2000[k];
                            L_003B3228 *w = (L_003B3228 *)s->starts;
                            if (c0 + 10 < *(s32 *)((u8 *)s + 0x44 + k * 4)) {
                                D_L22_001E2084 = k;
                            }
                            if (t2 != pvars->phrase_frame) {
                                if (t2 + 10 < s->starts[k] + s->durations[k]) {
                                    D_L22_001E2084 = k;
                                }
                            }
                            if (D_L22_001E2000[k] - 10 > w->v[k] + *(s32 *)((u8 *)s + 0x84 + k * 4)) {
                                D_L22_001E2084 = k;
                            }
                            if (D_L22_001E2040[k] != s->buttons[k]) {
                                D_L22_001E2084 = k;
                            }
                        }
                        k++;
                    } while (s->buttons[k] > 0);
                }
                if (D_L22_001E2084 >= 0) {
                    func_003A52A0(0x24, 0, moby);
                    func_L01_004450F0(moby, 0x17, -1);
                } else if (D_L22_001E2080 == 0 && D_L22_001E1FB8 + 1 >= k) {
                    func_L01_004450F0(moby, 0x16, -1);
                }
            }
        }
        break;
    case 22:
        {
            S_003B3228 *s = &D_L22_002BA430[pvars->phrase_ids[pvars->phrase_index]];
            u8 *v;
            if (func_L01_004561B8(moby) != 0) {
                if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                }
                pvars->w4B0 = func_00382468(2) + 1;
                pvars->text_id = s->w0;
                func_L22_003B8100(moby);
            }
            if (moby->state_frames == 0x32) {
                func_L22_003B8100(moby);
                if (pvars->w4B0 > 0) {
                    func_L01_0050FB40(10.0f, func_00382468(8) + 6, 0);
                    pvars->w4B0--;
                    moby->state_frames = (func_00382498(0, 0x1E) * 5 + 2) / 6;
                } else {
                    func_L01_0050FB40(10.0f, 1, 0);
                }
            }
            v = D_001D52FC_003B3228;
            pvars->phrase_frame++;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_004450F0(moby, 0x18, -1);
            }
        }
        break;
    case 25:
        {
            S_003B3228 *s = &D_L22_002BA430[pvars->phrase_ids[pvars->phrase_index]];
            u8 *v;
            if (func_L01_004561B8(moby) != 0) {
                func_L01_0050FB40(10.0f, 1, 0);
                if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                }
                pvars->text_id = s->wC4;
                func_L22_003B8100(moby);
            }
            v = D_001D52FC_003B3228;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_004450F0(moby, 0x1C, -1);
            }
        }
        break;
    case 23:
        {
            u8 *v;
            if (func_L01_004561B8(moby) != 0) {
                pvars->w4B0 = func_00382468(2) + 1;
                func_L01_0050FB40(10.0f, func_00382498(0, 3) + 0xE, 0);
                if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                }
                pvars->text_id = func_00382498(0, 8) + 0xA28;
                func_L22_003B8100(moby);
            } else {
                                if (((D_001A4BE0_003B3228.wC08 & 2) && D_001A4BE0_003B3228.m25C0->anim2 != 0) || ((moby->b60 & 2) && moby->anim2 != 0)) {
                    if (pvars->w4B0 >= 2) {
                        func_L01_0050FB40(10.0f, func_00382498(0, 3) + 0xE, 0);
                        pvars->w4B0--;
                    } else if (pvars->w4B0 == 1) {
                        func_L01_0050FB40(10.0f, 1, 0);
                        if (moby->anim2 != func_00382498(0x13, 0x16)) {
                            func_003C3A10(moby, func_00382498(0x13, 0x16), 0, 8);
                        }
                        pvars->w4B0--;
                    } else {
                        func_L01_0050FB40(10.0f, 1, 0);
                        if (moby->anim2 != 0) {
                            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                        }
                    }
                }
            }
            v = D_001D52FC_003B3228;
            if ((*(u32 *)(v + 0x1A0) & 0x40) && !(*(u32 *)(v + 0x1AC) & 0x40)) {
                func_L01_004450F0(moby, 0x1A, -1);
            }
        }
        break;
    case 26:
        {
            u8 *v;
            if (func_L01_004561B8(moby) != 0) {
                func_L01_0050FB40(10.0f, 1, 0);
                if (moby->anim2 != 0) {
                    func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
                }
                pvars->text_id = 0x15F3;
                func_L22_003B8100(moby);
                if ((pvars->retry_count + 1) % 5 == 0 && pvars->phrase_ids[pvars->phrase_index] < 4 && D_L22_002E79F0[0] == 0
                    && D_L22_002E79F0[9] == -1 && D_001CCFD0[0x1B] == 0 && D_001CCFD0[9] == D_L22_002E79F0[9]
                    && D_001CCFD0[0x25] == 0) {
                    D_L22_002E79F0[9] = 0xB96;
                    D_L22_002E79F0[10] = 0x39;
                }
            }
            if ((*(u32 *)(D_001D52FC_003B3228 + 0x1A0) & 0x40) && !(*(u32 *)(D_001D52FC_003B3228 + 0x1AC) & 0x40)) {
                func_L01_004450F0(moby, 0x1B, -1);
            } else if ((*(u32 *)(D_001D52FC_003B3228 + 0x1A0) & 0x10) && !(*(u32 *)(D_001D52FC_003B3228 + 0x1AC) & 0x10)) {
                func_L01_004450F0(moby, 0x1D, -1);
            }
        }
        break;
    case 24:
        {
            S_003B3228 *s = &D_L22_002BA430[pvars->phrase_ids[pvars->phrase_index]];
            s32 k;
            s32 t;
            s32 x;
            if (func_L01_004561B8(moby) != 0) {
                func_L01_0050FB40(10.0f, 1, 0);
                pvars->text_id = s->wC4;
                vecs[0] = D_L22_001DFE80[pvars->w4BC].v30;
                vecs[3] = moby->pos;
                vecs[4] = D_001A4C60;
                func_003C4098(0.25f, &vecs[2], &vecs[3], &vecs[4]);
                vecs[2].z += 0.25f;
                qzero(&vecs[1]);
                vecs[1].y = -func_0038D160(func_0038CF38(&vecs[0], &vecs[2]), vecs[2].z - vecs[0].z);
                vecs[1].z = func_0038D160(vecs[2].x - vecs[0].x, vecs[2].y - vecs[0].y);
                func_L01_003EB350(0, &vecs[0]);
                func_L01_003EB3C0(0, &vecs[1]);
                pvars->w494 = 0;
                pvars->phrase_frame = 0;
                func_L22_003B8100(moby);
            }
            k = 0;
            frame = pvars->phrase_frame + 1;
            pvars->phrase_frame = frame;
            {
                s32 dur = s->w148[pvars->w494];
                s32 val;
                s32 end;
                t = s->w108[pvars->w494];
                val = s->wC8[pvars->w494];
                end = t + dur;
                if (t <= frame && frame <= end) {
                    k = val;
                } else if (end < frame) {
                    pvars->w494++;
                }
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            if (moby->anim2 != x) {
                func_003C3A10(moby, x, 0, 0xA);
            }
            if (moby->state_frames >= 0x65 && (*(u32 *)(D_001D52FC_003B3228 + 0x1A0) & 0x40)) {
                func_L01_004450F0(moby, 0x1C, -1);
            }
        }
        break;
    case 27:
        if (func_L01_004561B8(moby) != 0) {
            pvars->retry_count++;
            func_L01_0050FB40(17.0f, 1, 0);
            func_L22_003B8100(moby);
        }
        if (pvars->w468 == 0 && pvars->retry_count >= 5) {
            func_L01_004450F0(moby, 0x1D, -1);
        } else {
            func_L01_004450F0(moby, 0x15, -1);
        }
        break;
    /* A phrase is complete: go on to the next one, or end the conversation as won. */
    case 28:
        if (func_L01_004561B8(moby) != 0 && moby->anim2 != 0) {
            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 8);
        }
        func_L01_0050FB40(17.0f, 1, 0);
        func_L22_003B8100(moby);
        pvars->retry_count = 0;
        if (++pvars->phrase_index < 8 && pvars->phrase_ids[pvars->phrase_index] > 0) {
            func_L01_004450F0(moby, 0x15, -1);
        } else {
            pvars->w4A0++;
            if (moby->uid & 1) {
                u8 *kill_count = &D_001BBE90[((s16)moby->uid >> 1) + (D_001D545C_003B3228 << 10)];
                if (((*kill_count >> 4) & 7) != 7) {
                    *kill_count += 0x10;
                }
            } else {
                u8 *kill_count = &D_001BBE90[((s16)moby->uid >> 1) + (D_001D545C_003B3228 << 10)];
                if ((*kill_count & 7) != 7) {
                    *kill_count += 1;
                }
            }
            if (D_001D545C_003B3228 == 0x16) {
                if (moby->uid & 1) {
                    u8 *kill_count = &D_001BBE90[((s16)moby->uid >> 1) + (D_001D545C_003B3228 << 10)];
                    if (((*kill_count >> 4) & 7) != 7) {
                        *kill_count += 0x10;
                    }
                } else {
                    u8 *kill_count = &D_001BBE90[((s16)moby->uid >> 1) + (D_001D545C_003B3228 << 10)];
                    if ((*kill_count & 7) != 7) {
                        *kill_count += 1;
                    }
                }
            }
            pvars->b3E = 1;
            if (pvars->w4A8 >= 0) {
                func_L01_00456230(D_L22_001DFD9C + (pvars->w4A8 << 8), 1);
            }
            func_L01_004450F0(moby, 0x1D, -1);
        }
        break;
    case 29:
        func_L22_003B6EE8(moby, 0);
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0 && moby->anim2 != 0) {
            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 5);
        }
        if (fabs_asm(pvars->f528 - moby->yaw) < 0.08726646f) {
            S_003B3228 *s = &D_L22_002BA430[pvars->phrase_index];
            s32 k = 0;
            s32 t;
            s32 x;
            s32 fl;
            s32 st;
            frame = pvars->phrase_frame + 1;
            pvars->phrase_frame = frame;
            {
                s32 dur = s->durations[pvars->w494];
                s32 val;
                s32 end;
                t = s->starts[pvars->w494];
                val = s->buttons[pvars->w494];
                end = t + dur;
                if (t <= frame && frame <= end) {
                    k = val;
                } else if (end < frame) {
                    pvars->w494++;
                }
            }
            if (!(1 < (u32)(D_001D6694 - 1))) {
                k = 0;
            }
            x = 0;
            if (k) {
                x = k + 10;
            }
            st = D_001A4BE0_003B3228.w25C4;
            fl = 0;
            if (st != 0x58) {
                if (st != 0x74) {
                    fl = 1;
                }
            }
            if (moby->anim2 != x) {
                func_L01_00444F38(moby, x, 0, 0xA, fl ? 0 : 0x10);
            }
            if (s->buttons[pvars->w494] < 0 || (pvars->m47C != 0 && pvars->m47C->b95 != 1)) {
                func_L01_004450F0(moby, 4, -1);
            }
        } else {
            func_L01_0045BD10(pvars->f528, moby);
        }
        break;
    case 30:
        if (func_L01_004561B8(moby) != 0 && moby->anim2 != 3) {
            func_003C3A10(moby, 3, func_00382468(moby->cls->p54->b10), 8);
        }
        if (func_L01_0045A748(moby, &pvars->v510) == 0x80) {
            func_L01_004450F0(moby, 0x1F, -1);
        }
        break;
    case 31:
        if (func_L01_004561B8(moby) != 0 && moby->anim2 != 3) {
            func_003C3A10(moby, 3, func_00382468(moby->cls->p54->b10), 8);
        }
        if (fabs_asm(pvars->f528 - moby->yaw) < 0.08726646f) {
            func_L01_004450F0(moby, 0x21, -1);
        } else {
            func_L01_0045BD10(pvars->f528, moby);
        }
        break;
    case 32:
        if (moby->state_frames >= 0x19) {
            func_L01_00456230(moby, 1);
            func_L01_004450F0(moby, 0x21, -1);
        }
        break;
    case 33:
        if (moby->anim2 != 0) {
            func_003C3A10(moby, 0, func_00382468(moby->cls->p48->b10), 7);
        }
        func_L01_0045A9F0(moby);
        func_L01_004450F0(moby, 4, 1);
        break;
    }
    {
        H_003B3228 *h = &D_001A4BE0_003B3228;
        f32 f = func_0038D160(D_L22_001DFE80[pvars->w4B8].v30.x - moby->pos.x, D_L22_001DFE80[pvars->w4B8].v30.y - moby->pos.y);
        f32 g = func_0038D160(h->x80 - moby->pos.x, h->y84 - moby->pos.y);
        if ((u32)(moby->b95 - 1) < 2 && pvars->phrase_ids[0] > 0 && pvars->w4A0 == 0 && h->m25C0 != 0
            && ((h->m25C0)->oclass == 0x173B || (h->m25C0)->oclass == 0x1A4E)) {
            if (func_0038DBA0(g, f) < 2.0943952f && func_0038CF38(&moby->pos, &(h->m25C0)->pos) < 5.0f) {
                func_L01_00404808(func_L22_003B7150, moby);
            }
        }
        if (moby->b95 == 5) {
            func_L22_003B83A0(moby);
        }
        func_L22_003B6B90(moby);
    }
}
/* localdecomp:end func_L22_003B3228 */

/* localdecomp:start func_L22_003B5EF8 */
#include "vu0.h"

typedef int Q_003B5EF8 __attribute__((mode(TI)));
typedef union {
    Q_003B5EF8 q;
    f32 f[4];
} V_003B5EF8;
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003B5EF8;
typedef struct { V_003B5EF8 r[4]; } M_003B5EF8;
typedef struct { u8 pad[0x4A0]; s32 n4A0; } P_003B5EF8;

extern s32 func_L22_003B6698(u8 *);
extern void func_L03_0043BE98(void *, void *, s32, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L22_003B72F0(u8 *, V_003B5EF8 *, s32, f32);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D570(void *, void *);
extern void func_0038D328(void *, void *);
extern void func_0038D640(void *, void *, void *);
extern void func_0038D590(void *, void *);
extern s32 func_L01_00452F78(void *, s32, s32, s32);
extern void func_L22_003B6C58_003B5EF8(u8 *);
extern void func_L02_003A5010(s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

extern S_003B5EF8 D_L22_00236640_003B5EF8;
extern u8 D_001BBE90[];
typedef struct { u8 pad[0x80]; f32 x; f32 y; } H_003B5EF8;
extern H_003B5EF8 D_001A4BE0;
extern s32 D_001D545C;
extern s32 D_L22_001DF8C0;
extern u8 *D_L22_001DFD9C;
extern s32 D_L22_001E9858[];
extern V_003B5EF8 D_L22_001DE460 __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DE460, 4");
extern V_003B5EF8 D_L22_001DE470 __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DE470, 4");

/* Per-frame housekeeping for the talking creature, run before its behavior: initializes it in
   state 0, handles damage, infection, death and linked mobys, and searches for a target once
   every eight frames. Returns 1 when the caller must stop (just initialized or destroyed). */
s32 func_L22_003B5EF8(u8 *moby) {
    u8 *pvars;
    u8 *marker;
    u16 uid;
    u16 id3;
    u16 id4;
    s32 b;
    s32 was_targeting;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0 && func_L22_003B6698(moby)) {
        return 1;
    }
    func_L03_0043BE98(moby, pvars + 0x240, 0, 4, moby[0x20] != 6);
    uid = *(u16 *)(moby + 0xB2);
    if (!D_L22_00236640_003B5EF8.spent[(s16)uid]) {
        b = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
        if (!(((uid & 1) ? b >> 4 : b) & 7) && D_001D545C != 22) {
            func_L01_00452860(moby, pvars + 0x30, 0);
        }
    }
    if (((P_003B5EF8 *)pvars)->n4A0 > 0 && *(s32 *)(pvars + 0x464) != -1 && moby[0x95] == 1
        && (D_L22_001DF8C0 & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
        marker = D_L22_001DFD9C + (*(s32 *)(pvars + 0x464) << 8);
        if (func_L01_0040E570(moby + 0x10, marker + 0x10) > 0.1f) {
            V_003B5EF8 v;
            v = *(V_003B5EF8 *)(marker + 0x10);
            func_L22_003B72F0(moby, &v, 1, func_0038D160(D_001A4BE0.x - *(f32 *)(marker + 0x10),
                                                      D_001A4BE0.y - *(f32 *)(marker + 0x14)));
        }
        if (*(s32 *)(pvars + 0x530)) {
            u16 k = *(u16 *)(moby + 0xB2);
            if (k & 1) {
                u8 *c = &D_001BBE90[((s16)k >> 1) + (D_001D545C << 10)];
                if (((*c >> 4) & 7) != 7) {
                    *c += 0x10;
                }
            } else {
                u8 *c = &D_001BBE90[((s16)k >> 1) + (D_001D545C << 10)];
                if ((*c & 7) != 7) {
                    *c += 1;
                }
            }
        }
    }
    if (*(s32 *)(pvars + 0x530)) {
        uid = *(u16 *)(moby + 0xB2);
        if (D_L22_00236640_003B5EF8.spent[(s16)uid]
            || (b = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)], ((uid & 1) ? b >> 4 : b) & 7)) {
            if (moby[0x95] == 1) {
                ((P_003B5EF8 *)pvars)->n4A0++;
                marker = D_L22_001DFD9C + (*(s32 *)(pvars + 0x464) << 8);
                if (func_L01_0040E570(moby + 0x10, marker + 0x10) > 0.1f) {
                    V_003B5EF8 v;
                    v = *(V_003B5EF8 *)(marker + 0x10);
                    func_L22_003B72F0(moby, &v, 1, func_0038D160(D_001A4BE0.x - *(f32 *)(marker + 0x10),
                                                              D_001A4BE0.y - *(f32 *)(marker + 0x14)));
                }
            }
        }
    }
    if (*(u8 **)(pvars + 0x48C)) {
        func_L01_0044FD88(moby, *(u8 **)(pvars + 0x48C), 3, 0);
        {
            V_003B5EF8 v;
            M_003B5EF8 joint_matrix;
            M_003B5EF8 spin_matrix;

            func_0038CE20(&v, *(u8 **)(pvars + 0x48C) + 0xC0, D_L22_001DE460.f[0]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            func_0038CE20(&v, *(u8 **)(pvars + 0x48C) + 0xD0, D_L22_001DE460.f[1]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            func_0038CE20(&v, *(u8 **)(pvars + 0x48C) + 0xE0, D_L22_001DE460.f[2]);
            vec_add_ba(*(u8 **)(pvars + 0x48C) + 0x10, *(u8 **)(pvars + 0x48C) + 0x10, &v);
            func_0038D570(&joint_matrix, *(u8 **)(pvars + 0x48C) + 0xC0);
            func_0038D328(&spin_matrix, &D_L22_001DE470);
            func_0038D640(&joint_matrix, &joint_matrix, &spin_matrix);
            func_0038D590(*(u8 **)(pvars + 0x48C) + 0xC0, &joint_matrix);
        }
    }
    if (D_001D545C != 22 || (*(s32 *)(pvars + 0x53C)
        && (D_L22_00236640_003B5EF8.spent[(s16)(id3 = *(u16 *)(moby + 0xB2))]
            || (b = D_001BBE90[((s16)id3 >> 1) + (D_001D545C << 10)], ((id3 & 1) ? b >> 4 : b) & 7)))) {
        if (func_L01_00452F78(moby, 0, 0, 0)) {
            func_L22_003B6C58_003B5EF8(moby);
        }
    }
    if (D_001D545C == 22) {
        id4 = *(u16 *)(moby + 0xB2);
        if (!D_L22_00236640_003B5EF8.spent[(s16)id4]) {
            b = D_001BBE90[((s16)id4 >> 1) + (D_001D545C << 10)];
            if (!(((id4 & 1) ? b >> 4 : b) & 7)) {
                moby[0xA8] = 0xFF;
            }
        }
    }
    if (pvars[0x3E] == 2 || pvars[0x5E] || pvars[0x60]) {
        func_L02_003A5010((s32)moby);
        return 1;
    }
    if (pvars[0x5F]) {
        func_L01_00456BD0(moby, 5);
    } else if (*(f32 *)(pvars + 0x30) > 0.0f) {
        func_L01_00456BD0(moby, 3);
    }
    if ((*(s16 *)(moby + 0xB2) + 8) % 8 != D_L22_001DF8C0 % 8) {
        return 0;
    }
    was_targeting = *(s16 *)(pvars + 0x234) == 1;
    if (pvars[0x5F]) {
        if (moby[0x95] == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x430), (s32)(pvars + 0x4F0), 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x434), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x438), (s32)(pvars + 0x4F0), 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x43C), 10.0f, 1.0f);
        }
    } else {
        if (moby[0x95] == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x430), (s32)(pvars + 0x4F0), 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x434), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x438), (s32)(pvars + 0x4F0), 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x43C), 10.0f, 1.0f);
        }
    }
    if (*(s16 *)(pvars + 0x234) == 1 && !was_targeting) {
        V_003B5EF8 from;
        V_003B5EF8 to;

        from = *(V_003B5EF8 *)(moby + 0x10);
        from.f[2] += 1.0f;
        to = *(V_003B5EF8 *)(pvars + 0x220);
        to.f[2] += 1.0f;
        if (func_003D3CB0(&from, &to, 0, moby, 0) && D_L22_001E9858[0] != *(s32 *)(pvars + 0x230)) {
            *(s16 *)(pvars + 0x234) = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L22_003B5EF8 */
