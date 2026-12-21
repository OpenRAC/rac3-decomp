#include "common.h"

/* localdecomp:start func_L40_0041B820 */
/* scramble shaped after func_L39_0055AD78 in L39_005598D8.c (same 0x19E4 check-byte scramble) */
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
__asm__(".extern D_L40_00249330, 32");
extern u8 D_L40_003BFE20[];
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L40_0041B6B8(void *moby, s32 type, s32 val, f32 f);

typedef struct { f32 f0; u8 pad4[0x10]; s32 f14; u8 pad18[0x1C]; s32 f34; s32 f38; u8 pad3C[0x14]; s32 f50; } V_0041B820;

/* crank_release_player: lets the player gripping the crank go: clears its flag, puts it back in its normal state unless it is already in the vehicle state (decoded value 0x31), returns the crank to state 1,
 * restores the local camera, and, with announce set on a local player, sends crank_event_send_progress (and a second one when the crank is the held kind).
 * @param crank the crank moby
 * @param announce non-zero to send the progress events */
void func_L40_0041B820(u8 *crank, s32 announce) {
    V_0041B820 *crank_vars;
    u8 *player;
    u8 *w;
    s16 flag;
    long t;
    s32 x;
    s32 i;

    crank_vars = *(V_0041B820 **)(crank + 0x68);
    player = 0;
    if (crank_vars->f50 >= 0) {
        player = D_L40_00249330[crank_vars->f50];
    }
    if (player != 0) {
        w = *(u8 **)(player + 0x2524);
        *(u16 *)(w + 0x34) &= 0x7FFF;
        if (*(u8 **)(player + 0x2530) != 0 && (*(u8 **)(player + 0x2530))[0x27B] != 0) {
            u32 buf[2];
            u8 *b;
            u8 *p;
            flag = 0;
            p = player + 0x19E4;
            t = *p;
            x = 0;
            if (t != 0) {
                s32 m;
                s32 k;
                s32 n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x = buf[1];
            }
            if ((x ^ 0x31) == 0) {
                flag++;
            }
        } else {
            flag = 0;
        }
        if (!(u8)flag) {
            (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0, 1, 0, 1);
        }
        func_L01_004450F0(crank, 1, -1);
        if (player[0x1A14] != 0) {
            func_L01_003EB5E0(player[0x24C9], 2);
        }
        if (announce != 0 && player[0x1A14] != 0) {
            ((void (*)(void *, s32, s32, s32, f32))func_L40_0041B6B8)(crank, 1, 1, 250, crank_vars->f0);
            if (crank_vars->f34 != 0) {
                ((void (*)(void *, s32, s32, s32, f32))func_L40_0041B6B8)(crank, 1, 1, crank_vars->f38 * 1000, 0.0f);
            }
        }
    }
    crank_vars->f14 = 0;
    crank_vars->f50 = -1;
}
/* localdecomp:end func_L40_0041B820 */

/* localdecomp:start func_L40_0041B9F0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x14];
    void (*fn14)(void *);
    u8 pad18[0x30 - 0x18];
    void (*fn30)(void *);
    void (*fn34)(void *, s32, s32, s32, s32);
} VT_0041B9F0;

typedef struct {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 pad44[0xF8 - 0x44];
    f32 fF8;
} W_0041B9F0;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x27B - 0x1C];
    u8 b27B;
} H_0041B9F0;

typedef struct {
    u8 pad0[0x14];
    VT_0041B9F0 *vt;
    u8 pad18[0xA0 - 0x18];
    vu0_v4 pos;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    u8 padBC[0x110 - 0xBC];
    f32 f110;
    f32 f114;
    u8 pad118[0x2F0 - 0x118];
    s32 w2F0;
    u8 pad2F4[0x450 - 0x2F4];
    s32 w450;
    u8 pad454[0x46A - 0x454];
    u8 b46A;
    u8 pad46B[0x478 - 0x46B];
    s32 w478;
    u8 pad47C[0x618 - 0x47C];
    s32 w618;
    s32 w61C;
    u8 pad620[0xFD0 - 0x620];
    f32 fFD0;
    u8 padFD4[0x19E4 - 0xFD4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 b1A14;
    u8 pad1A15[0x23B8 - 0x1A15];
    f32 f23B8;
    u8 pad23BC[0x251C - 0x23BC];
    s32 w251C;
    u8 pad2520[4];
    W_0041B9F0 *w;
    u8 pad2528[0x2530 - 0x2528];
    H_0041B9F0 *h;
    s32 w2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 team;
    s32 w254C;
} P_0041B9F0;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 wC;
    u8 pad10[4];
    u32 w14;
    f32 f18;
    f32 f1C;
    u8 pad20[4];
    f32 f24;
    u8 pad28[0x30 - 0x28];
    f32 f30;
    s32 w34;
    u8 pad38[4];
    f32 f3C;
    vu0_v4 v40;
    s32 w50;
    f32 f54;
    f32 f58;
    s32 w5C;
} V_0041B9F0;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    V_0041B9F0 *pv;
    u8 pad6C[0x96 - 0x6C];
    u16 h96;
    u8 pad98[0xF8 - 0x98];
    f32 fF8;
} M_0041B9F0;

typedef union {
    vu0_v4 v;
    u8 b[8];
    u32 w[2];
} Buf_0041B9F0;

extern vu0_v4 D_L40_0025B9A0;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D328(void *, void *);
extern void func_L01_0040E408(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004482A0(f32 *, f32, f32, f32, f32, f32 *);
extern void func_L01_00448690(void *, f32, f32, s32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern s32 func_L39_0066C828(void *, s32, s32);
extern s32 func_L39_005601F8(void *);
extern void func_L40_0041B770(void *, s32);
extern void func_L40_0041B820(u8 *, s32);

static inline u32 Dec_0041B9F0(u8 *q) {
    Buf_0041B9F0 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

#define Out_0041B9F0(g) ({ \
    s16 r_; \
    if ((g)->h != 0 && (g)->h->b27B != 0) { \
        r_ = 0; \
        if ((Dec_0041B9F0(&(g)->b19E4) ^ 0x31) == 0) { \
            r_++; \
        } \
    } else { \
        r_ = 0; \
    } \
    r_; })

/* crank_update: update of a Siege node's capture crank (a wheel the player grips and turns; node_crank_poll reads its progress): state 0 snaps it to the ground; 1 waits and, when a local player within 3, facing it, on the button and with no enemy within 4.5 uses it, sends crank_event_send_grab;
 * 3 and 4 (turning one way or the other) walk the player around the wheel from the stick, set its walk animation, add the angle turned to the progress (pVar +0x0 = angle / (f30 * 2 pi), clamped 0..1)
 * and let go when the player moves away, hits the cancel button or the progress is held full too long; 5 holds it at full. The player's own vtable +0x30 is called each frame.
 * @param moby the crank */
void func_L40_0041B9F0(M_0041B9F0 *moby) {
    V_0041B9F0 *crank_vars = moby->pv;
    P_0041B9F0 *g;

    if (crank_vars == 0) {
        moby->fF8 = func_0038DAB8(moby->fF8, 0.12566371f);
        return;
    }
    g = 0;
    if (crank_vars->w50 >= 0) {
        g = (P_0041B9F0 *)D_L40_00249330[crank_vars->w50];
    }
    if (g != 0) {
        if ((Dec_0041B9F0(&g->b19E4) ^ 0x37) != 0) {
            func_L40_0041B820((u8 *)moby, 1);
            return;
        }
        if ((u8)Out_0041B9F0(g)) {
            func_L40_0041B820((u8 *)moby, 1);
            return;
        }
    }
    if (g != 0 && g->b1A14 != 0) {
        s32 a = crank_vars->f58 * 10.0f;
        s32 b = crank_vars->f0 * 10.0f;
        if ((u32)(moby->state - 3) < 2 && a != b) {
            ((void (*)(void *, s32, s32, s32, f32))func_L40_0041B6B8)(moby, 0, 0, 250, crank_vars->f0);
        }
    }
    crank_vars->f58 = crank_vars->f0;
    if (g == 0 && crank_vars->w50 >= 0) {
        crank_vars->w50 = -1;
        if ((u32)(moby->state - 3) < 2) {
            func_L01_004450F0(moby, 1, -1);
        }
    }
    switch (moby->state) {
    case 0:
        func_L39_0066C828(moby, -1, 1);
        {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->pos;
            b = moby->pos;
            a.z += 0.5f;
            b.z -= 0.5f;
            if (func_003D3CB0(&a, &b, 0x12, moby, 0)) {
                moby->pos = D_L40_0025B9A0;
                moby->pos.z -= 0.3f;
            }
        }
        crank_vars->f3C = moby->pos.z;
        moby->pos.z = crank_vars->f3C;
        crank_vars->wC = 0;
        crank_vars->f4 = crank_vars->f0;
        func_L01_004450F0(moby, 1, -1);
        qzero(&crank_vars->v40);
        crank_vars->w5C = -1;
        crank_vars->w50 = -1;
        break;
    case 1: {
        s32 i;
        if (moby->pos.z < crank_vars->f3C) {
            moby->pos.z = moby->pos.z + 0.060000002f;
        }
        if (moby->pos.z > crank_vars->f3C) {
            moby->pos.z = crank_vars->f3C;
        }
        for (i = 0; i < 8; i++) {
            f32 ang;
            f32 dz;
            f32 dist;
            s32 pressed;
            g = (P_0041B9F0 *)D_L40_00249330[i];
            if (g == 0 || g->b1A14 == 0) {
                continue;
            }
            if ((Dec_0041B9F0(&g->b19E4) ^ 0x31) == 0 || g->w254C != 0) {
                continue;
            }
            if ((Dec_0041B9F0(&g->b19E6) ^ 0x14) == 0 || g->w251C != 0) {
                continue;
            }
            ang = func_0038DBA0(g->fB8, func_0038D160(moby->pos.x - g->pos.x, moby->pos.y - g->pos.y));
            dz = fabs_asm(g->pos.z - 0.3f - moby->pos.z);
            pressed = func_L01_004606E8(0x80, 10, 0, g->w2534);
            dist = func_0038CF38(&moby->pos, &g->pos);
            if (dist < 3.0f && g->b46A == 0) {
                if (ang < 1.9198622f && dz < 0.2f && crank_vars->w14 >= 0x4C && g->w478 == 10 && g->w450 != 0 &&
                    pressed != 0 && moby->pos.z == crank_vars->f3C) {
                    s32 ok = 1;
                    s32 j;
                    crank_vars->f54 = 0.0f;
                    for (j = 0; j < 8; j++) {
                        P_0041B9F0 *o = (P_0041B9F0 *)D_L40_00249330[j];
                        if (o == 0 || o == g || o->team == g->team) {
                            continue;
                        }
                        if ((Dec_0041B9F0(&o->b19E6) ^ 0x14) == 0) {
                            continue;
                        }
                        if (func_0038CF00(&moby->pos, &o->pos) < 4.5f) {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok) {
                        if (func_L39_005601F8(moby) == 0) {
                            func_L40_0041B770(moby, i);
                        }
                        break;
                    }
                } else {
                    if (dist < 3.0f && ang < 1.9198622f && dz < 0.2f) {
                    }
                    if (dist < 3.0f && ang < 1.9198622f) {
                    }
                }
            }
        }
        if (crank_vars->w50 == -1) {
            crank_vars->w14++;
        }
        break;
    }
    case 3: {
        if (g->b1A14 == 0) {
            if ((Dec_0041B9F0(&g->b19E4) ^ 0x37) != 0) {
                g->vt->fn34(g, 0x37, 1, 0, 1);
            }
        }
        {
            vu0_v4 dir;
            vu0_v4 step;
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 sp;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 d;
            f32 t;
            s32 k;

            g->w->h34 |= 0x8000;
            rot = (vu0_v4){0.0f, 0.0f, g->f23B8, 0.0f};
            qzero(&dir);
            if (g->b1A14 != 0) {
                rot.z = g->h->f18;
            }
            yaw = func_0038D160(moby->pos.x - g->pos.x, moby->pos.y - g->pos.y);
            if ((func_L01_004606E8(0x80, 6, 0, g->w2534) && g->w2F0 >= 0x33) ||
                func_0038CF38(&moby->pos, &g->pos) >= 4.0f || (u8)Out_0041B9F0(g)) {
                if (g->b1A14 != 0) {
                    func_L40_0041B820((u8 *)moby, 1);
                    if (crank_vars->w34 != 0 && crank_vars->f0 == 1.0f) {
                        func_L01_004450F0(moby, 5, -1);
                    } else {
                        func_L01_004450F0(moby, 1, -1);
                    }
                    return;
                }
            }
            if (crank_vars->f0 != 1.0f) {
                dir.x = -g->f110;
                dir.y = -g->f114;
            }
            len = func_0038CED8(&dir);
            if (1.0f < len) {
                func_L01_0040E408(&dir, &dir, len);
            }
            func_0038D328(mat, &rot);
            func_0038D028(&dir, &dir, mat);
            fwd.x = func_0038D098(g->w->fF8);
            fwd.y = func_0038D0B0(g->w->fF8);
            fwd.z = 0.0f;
            d = func_0038CE68(&crank_vars->v40, &dir) - crank_vars->f1C;
            if (0.0022f < d) {
                d = 0.0022f;
            }
            if (d < -0.0022f) {
                d = -0.0022f;
            }
            crank_vars->v40 = dir;
            crank_vars->f1C = crank_vars->f1C + d;
            if (0.07400001f < crank_vars->f1C) {
                crank_vars->f1C = 0.07400001f;
            }
            if (crank_vars->f1C < 0.0f) {
                crank_vars->f1C = 0.0f;
            }
            if (fabs_asm(crank_vars->f1C) < 0.00055f) {
                crank_vars->f1C = 0.0f;
            }
            func_0038CF68(&step, &fwd, crank_vars->f1C);
            if (g->w618 & 2) {
                if (g->w->b43 == 0x33) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 6.0f);
                }
            }
            if (g->w->b43 != 0x33 && g->w61C == 0) {
                if (g->w->b42 == 0x30 && fabs_asm(crank_vars->f1C) == 0.0f) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 12.0f);
                } else if (g->w->b42 == 0x2F) {
                    if (0.0f < crank_vars->f1C && crank_vars->f0 != 1.0f) {
                        func_L39_0062B4A8(g, 0x30, 0, 0, 12.0f);
                    }
                } else if (g->w->b42 == 0x30 && 0.044400007f < crank_vars->f1C) {
                    func_L39_0062B4A8(g, 0x31, 0, 0, 12.0f);
                } else if (g->w->b42 == 0x31 && crank_vars->f1C < 0.029600004f) {
                    func_L39_0062B4A8(g, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->f0 == 1.0f) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 12.0f);
                }
            }
            z = g->pos.z;
            vec_add_ba(&g->pos, &g->pos, &step);
            ang = func_0038D160(moby->pos.x - g->pos.x, moby->pos.y - g->pos.y);
            step.x = func_0038D098(ang) * -1.05f;
            step.y = func_0038D0B0(ang) * -1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->pos, &step);
                vec_sub_ab(&off, &tgt, &g->pos);
                off.z = 0.0f;
                sp = -func_0038CED8(&off);
                func_L01_004482A0(&sp, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->f54);
                func_0038CF68(&off, &off, crank_vars->f54);
                vec_add_ba(&g->pos, &g->pos, &off);
            }
            g->pos.z = z;
            g->fFD0 = func_0038DAB8(1.5707964f, ang);
            func_L01_00448690(&g->fB8, g->fFD0, 0.12566371f, 0);
            crank_vars->f24 = crank_vars->f24 + 0.00392f;
            g->pos.z = g->pos.z - (crank_vars->f24 - 2.0f);
            {
                f32 fl = func_003C3D30(&g->pos, 0, 0, 0.5f);
                g->pos.z = g->pos.z - 2.0f;
                if (g->pos.z < fl) {
                    g->pos.z = fl;
                    crank_vars->f24 = 0.0f;
                }
            }
            if (g->w->b43 != 0x33) {
                t = func_0038DAB8(-0.2617994f, ang);
                func_L01_00448690(&moby->fF8, t, 0.06283186f, 0);
                if (1.0471976f < func_0038DB00(moby->fF8, t)) {
                    moby->fF8 = func_0038DB00(moby->fF8, 1.0471976f);
                } else if (func_0038DB00(moby->fF8, t) < -1.0471976f) {
                    moby->fF8 = func_0038DAB8(moby->fF8, 1.0471976f);
                }
            }
            crank_vars->f18 = crank_vars->f18 + func_0038DBA0(ang, yaw);
            crank_vars->f0 = crank_vars->f18 / (crank_vars->f30 * 6.2831855f);
            if (1.0f < crank_vars->f0) {
                crank_vars->f0 = 1.0f;
            }
            if (crank_vars->f0 < 0.0f) {
                crank_vars->f0 = 0.0f;
            }
            if (g->b1A14 == 0) {
                if (crank_vars->f0 == 1.0f) {
                    crank_vars->f0 = 0.999f;
                } else if (crank_vars->f0 == 0.0f) {
                    crank_vars->f0 = 0.001f;
                }
            }
            g->vt->fn30(g);
            if (crank_vars->f0 == 1.0f) {
                crank_vars->w5C = crank_vars->w50;
                moby->h96++;
                k = 0x78;
                if (crank_vars->w34 == 0) {
                    k = 0;
                }
                if (((k + 0x3C) * 5 + 2) / 6 < moby->h96 && g->b1A14 != 0) {
                    func_L40_0041B820((u8 *)moby, 1);
                    if (crank_vars->w34 != 0) {
                        func_L01_004450F0(moby, 5, -1);
                    } else {
                        func_L01_004450F0(moby, 1, -1);
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (g->b1A14 == 0) {
            if ((Dec_0041B9F0(&g->b19E4) ^ 0x37) != 0) {
                g->vt->fn34(g, 0x37, 1, 0, 1);
            }
        }
        {
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 dir;
            vu0_v4 step;
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 sp;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 d;
            f32 t;
            s32 k;

            rot = (vu0_v4){0.0f, 0.0f, g->f23B8, 0.0f};
            qzero(&dir);
            if (g->b1A14 != 0) {
                rot.z = g->h->f18;
            }
            yaw = func_0038DAB8(func_0038D160(moby->pos.x - g->pos.x, moby->pos.y - g->pos.y), 3.1415927f);
            if ((func_L01_004606E8(0x80, 6, 0, g->w2534) && g->w2F0 >= 0x33) ||
                func_0038CF38(&moby->pos, &g->pos) >= 4.0f || (u8)Out_0041B9F0(g)) {
                if (g->b1A14 != 0) {
                    func_L40_0041B820((u8 *)moby, 1);
                    func_L01_004450F0(moby, 1, -1);
                    return;
                }
            }
            if (0.0f < crank_vars->f0) {
                dir.x = g->f110;
                dir.y = g->f114;
            }
            len = func_0038CED8(&dir);
            if (1.0f < len) {
                func_L01_0040E408(&dir, &dir, len);
            }
            func_0038D328(mat, &rot);
            func_0038D028(&dir, &dir, mat);
            fwd.x = func_0038D098(g->w->fF8);
            fwd.y = func_0038D0B0(g->w->fF8);
            fwd.z = 0.0f;
            d = func_0038CE68(&crank_vars->v40, &dir) - crank_vars->f1C;
            if (0.0022f < d) {
                d = 0.0022f;
            }
            if (d < -0.0022f) {
                d = -0.0022f;
            }
            crank_vars->v40 = dir;
            crank_vars->f1C = crank_vars->f1C + d;
            if (0.07400001f < crank_vars->f1C) {
                crank_vars->f1C = 0.07400001f;
            }
            if (crank_vars->f1C < 0.0f) {
                crank_vars->f1C = 0.0f;
            }
            if (fabs_asm(crank_vars->f1C) < 0.00055f) {
                crank_vars->f1C = 0.0f;
            }
            func_0038CF68(&step, &fwd, crank_vars->f1C);
            if (g->w618 & 2) {
                if (g->w->b43 == 0x33) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 6.0f);
                }
            }
            if (g->w->b43 != 0x33 && g->w61C == 0) {
                if (g->w->b42 == 0x30 && fabs_asm(crank_vars->f1C) == 0.0f) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 12.0f);
                } else if (g->w->b42 == 0x2F) {
                    if (0.0f < crank_vars->f1C && 0.0f < crank_vars->f0) {
                        func_L39_0062B4A8(g, 0x30, 0, 0, 12.0f);
                    }
                } else if (g->w->b42 == 0x30 && 0.044400007f < crank_vars->f1C) {
                    func_L39_0062B4A8(g, 0x31, 0, 0, 12.0f);
                } else if (g->w->b42 == 0x31 && crank_vars->f1C < 0.029600004f) {
                    func_L39_0062B4A8(g, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->f0 == 0.0f) {
                    func_L39_0062B4A8(g, 0x2F, 0, 0, 12.0f);
                }
            }
            z = g->pos.z;
            vec_add_ba(&g->pos, &g->pos, &step);
            ang = func_0038DAB8(func_0038D160(moby->pos.x - g->pos.x, moby->pos.y - g->pos.y), 3.1415927f);
            step.x = func_0038D098(ang) * 1.05f;
            step.y = func_0038D0B0(ang) * 1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->pos, &step);
                vec_sub_ab(&off, &tgt, &g->pos);
                off.z = 0.0f;
                sp = -func_0038CED8(&off);
                func_L01_004482A0(&sp, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->f54);
                func_0038CF68(&off, &off, crank_vars->f54);
                vec_add_ba(&g->pos, &g->pos, &off);
            }
            g->pos.z = z;
            g->fFD0 = func_0038DAB8(1.5707964f, ang);
            func_L01_00448690(&g->fB8, g->fFD0, 0.12566371f, 0);
            crank_vars->f24 = crank_vars->f24 + 0.00392f;
            g->pos.z = g->pos.z - (crank_vars->f24 - 2.0f);
            {
                f32 fl = func_003C3D30(&g->pos, 0, 0, 0.5f);
                g->pos.z = g->pos.z - 2.0f;
                if (g->pos.z < fl) {
                    g->pos.z = fl;
                    crank_vars->f24 = 0.0f;
                }
            }
            if (g->w->b43 != 0x33) {
                t = func_0038DAB8(0.2617994f, ang);
                func_L01_00448690(&moby->fF8, t, 0.06283186f, 0);
                if (1.0471976f < func_0038DB00(moby->fF8, t)) {
                    moby->fF8 = func_0038DB00(moby->fF8, 1.0471976f);
                } else if (func_0038DB00(moby->fF8, t) < -1.0471976f) {
                    moby->fF8 = func_0038DAB8(moby->fF8, 1.0471976f);
                }
            }
            crank_vars->f18 = crank_vars->f18 - func_0038DBA0(ang, yaw);
            crank_vars->f0 = crank_vars->f18 / (crank_vars->f30 * 6.2831855f);
            if (1.0f < crank_vars->f0) {
                crank_vars->f0 = 1.0f;
            }
            if (crank_vars->f0 < 0.0f) {
                crank_vars->f0 = 0.0f;
            }
            if (g->b1A14 == 0) {
                if (crank_vars->f0 == 1.0f) {
                    crank_vars->f0 = 0.999f;
                } else if (crank_vars->f0 == 0.0f) {
                    crank_vars->f0 = 0.001f;
                }
            }
            g->vt->fn30(g);
            if (crank_vars->f0 == 0.0f) {
                moby->h96++;
                k = 0x78;
                if (crank_vars->w34 == 0) {
                    k = 0;
                }
                crank_vars->w5C = crank_vars->w50;
                if (moby->h96 >= ((k + 0x3C) * 5 + 2) / 6 && g->b1A14 != 0) {
                    func_L40_0041B820((u8 *)moby, 1);
                    func_L01_004450F0(moby, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 lo = crank_vars->f3C - 0.5f;
        if (lo < moby->pos.z) {
            moby->pos.z = moby->pos.z - 0.060000002f;
        }
        if (moby->pos.z < lo) {
            moby->pos.z = lo;
        }
        func_L40_0041B820((u8 *)moby, 0);
        break;
    }
    }
}
/* localdecomp:end func_L40_0041B9F0 */
