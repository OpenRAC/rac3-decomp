/* w6b (2026-12-02): 682 naive diff (was 1158), 1266/1266 instructions, aligned 141/141 rows (adiffl).
 * Changes: (1) p, body, prm, moby accessed through struct types (VehT/BodyT/PrmT/MobyT) instead of
 * *(T *)(x + off): MEM_IN_STRUCT stores no longer alias the addressable t, so t is CSE'd as retail
 * (the lim block's mov.s $f14,$f0) -- 1137 -> 683. (2) cam = D_001A4BE0 + 0x2260 set before the
 * 0x7B0 block: yaw's set loses its REG_EQUAL (no live-length doubling), so yaw beats reverse for $fp,
 * reverse is spilled to 0xD8 and the frame is 0x190 like retail. Side effect: cam sits in $s2/$s0
 * where retail rematerializes it after the moby[0x20]==3 block. (3) the 0x138 test reads the field
 * three times and sets sp after (retail's mov.s $f2,$f0); one temp per use of the old `k`.
 * Left: retail loads *yaw three times in the heading==*yaw block (cse2 merges the compare's load with
 * the else-arm call's here; a volatile read there -- not honest -- also gives retail's allocation);
 * spill-slot order (retail: reverse, speed, &probe[0], turn, &probe[1..3], &contact, list, &hit, sp+0x30);
 * the qzero loop's pointer counts down here; heading/gravity temp is $f20 in retail (same variable as
 * lim/steer: w10b reuses lim there, 132 aligned rows). Still needs s32 func_0038CB00(void *) in the file. */
/* Wave 13 (r27, 2026-11-28) replaces the earlier draft of this function (Opus draft (2026-11-14): about 208 aligned rows left; retail keeps yaw in $fp). */
/* w7c (2026-11-30), diagnosis only: retail's extra word at 0xD8 is `reverse` (spilled, stored 0 in the prologue and read back with lw 0xD8 after the probe calls), so here reverse sits in $fp where retail keeps yaw; retail's four &probe[i] spill slots are 0xE0/0xE8/0xEC/0xF0 against 0xEC..0xF8 here, the frame's extra 0x10. No C change found in the time box. */
#include "common.h"

/* func_L09_003C92E0 (wave 13 r27): the Opus draft of 2026-11-14 made to compile in its file. Its own
 * declarations conflicted with the file's (D_L09_001E009C is u8 *, D_L09_001DE8D0 vu0_v4[] .sdata,
 * func_003C4138 returns f32, func_0038CE20/func_003C4B50/func_L01_00446A70 take void *, func_L09_003C8740
 * is defined earlier with its own signature): those are now the file's exact declarations, with casts at
 * the uses. NOT LANDABLE AS IS: retail tests func_0038CB00's return (beqz v0 at +0x32C) but the file
 * declares it void (two earlier blocks); the call goes through a cast here only so the draft compiles. The
 * correction is the file's declaration: s32 func_0038CB00(void *), then call it directly. Under the file's
 * line: 1158 naive diff (1260 of retail's 1266 instructions), 254 aligned differing lines; the frame is
 * 0x10 smaller (retail keeps one more stack word, sw zero 0xD8 at entry) and retail keeps the yaw in fp
 * (draft row). */

/* localdecomp:start func_L09_003C92E0 */
#include "vu0.h"

extern u8 D_001A4BE0[];
typedef struct Moby {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x54 - 0x28];
    struct Moby *f54;
    u8 pad58[0x68 - 0x58];
    u8 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    s32 f9C;
    u8 padA0[0x100 - 0xA0];
} Moby;

extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 *D_L09_001ED940[];
extern vu0_v4 D_L09_001D9B60;
__asm__(".extern D_L09_001DE950, 8");
extern f32 D_L09_001DE950[] __attribute__((section(".sdata")));

extern void func_003C7C38();
extern void func_0038D5B0(u8 *, u8 *);
extern float func_0038DB00(float, float);
extern float func_0038DAB8(float, float);
extern float func_0038DBA0(float, float);
extern float func_0038D160(float, float);
extern void func_L01_004482A0(u8 *, u8 *, float, float, float, float);
extern float func_L01_004451A8(float);
extern float func_003C4088(float, float, float);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00448728(u8 *, float *, s32, float, float, float, float);
extern void func_00382760(void *, float, float, float);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040E6B8(u8 *, u8 *, float);
extern void func_L01_0040E728(u8 *, u8 *, float);
extern s32 func_003D4D00(u8 *, s32, u8 *, s32, float);
extern s32 func_003C4B50(void *);
extern float func_L01_0040E548(u8 *, u8 *);
extern float func_0038D098(float);
extern float func_0038D0B0(float);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern s32 func_L09_003C8740(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin, f32 speed, f32 unusedf, f32 radius);
extern void func_L09_003C8158(u8 *);
extern void func_0038CE90(vu0_v4 *, vu0_v4 *, vu0_v4 *);

typedef struct {
    u8 pad0[0x620];
    vu0_v4 f620;
    u8 pad630[0x20];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x44];
    f32 f6A0;
    f32 f6A4;
    f32 f6A8;
    u8 pad6AC[0x24];
    u8 *f6D0;
    u8 pad6D4[0x4];
    f32 f6D8;
    f32 f6DC;
    u8 pad6E0[0x18];
    f32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    u8 pad704[0x8];
    f32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x5];
    s16 f71A;
    s16 f71C;
    s16 f71E;
    u8 *f720;
    u8 pad724[0x68];
    u16 f78C;
    u8 pad78E[0x21];
    u8 f7AF;
    s32 f7B0;
} VehT;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5C[0x14];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
} PrmT;

typedef struct {
    u8 pad0[0xC0];
    vu0_v4 fC0;
    u8 padD0[0x8];
    f32 fD8;
    u8 padDC[0x4C];
    s16 f128;
    s16 f12A;
    u8 pad12C[0xC];
    f32 f138;
} BodyT;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 f10;
    u8 f20;
    u8 pad21[0x9B];
    u8 fBC;
    u8 padBD[0x33];
    vu0_v4 fF0;
} MobyT;

void func_L09_003C92E0(MobyT *moby) {
    vu0_v4 tmp;
    vu0_v4 hit[2];
    vu0_v4 delta;
    vu0_v4 saved;
    vu0_v4 spare[3];
    float push[4];
    vu0_v4 probe[4];
    float t;
    s32 contact;
    s32 reverse;
    float *speed;
    float *turn;
    s32 *list;
    VehT *p;
    BodyT *body;
    PrmT *prm;
    u8 *hero;
    u8 *pos;
    u8 *vel;
    float *yaw;
    float heading;
    float accel;
    float grip;
    float slide;
    float ratio;
    float drift;
    float top;
    float steer;
    float k;
    float sp;
    float cl;
    float th;
    float mn;
    float hd;
    float gv;
    float lim;
    float g;
    float dir;
    s32 i;
    s32 n;
    u8 **lp;
    Moby *m;
    Moby *mp;
    Moby *q;
    u8 *cam;
    u8 *gs;
    vu0_v4 *cv;
    u16 fl;

    reverse = 0;
    p = *(VehT **)((u8 *)moby + 0x68);
    heading = moby->fF0.z;
    body = (BodyT *)p->f6D0;
    prm = (PrmT *)p->f720;
    contact = 0;
    if (prm == 0) {
        return;
    }
    if (moby->fBC == 11 && (p->f710 & 8)) {
        return;
    }
    list = (s32 *)((u8 *)p + 0x7B4);
    vel = (u8 *)body + 0xC0;
    speed = (float *)((u8 *)p + 0x6D8);
    pos = (u8 *)moby + 0x10;
    turn = (float *)((u8 *)p + 0x6F8);
    for (i = 0; i < 7; i++) {
        if (list[i] != -1) {
            m = &((Moby *)D_L09_001E009C)[list[i]];
            m->f98 = *(s32 *)(m->f24 + 0x10);
        }
    }
    cam = D_001A4BE0 + 0x2260;
    if (p->f7B0 != -1) {
        mp = (Moby *)((Moby *)D_L09_001E009C)[p->f7B0].f68;
        q = mp->f54;
        if (q != 0) {
            q->f98 = *(s32 *)(q->f24 + 0x10);
            func_003C7C38(mp->f54);
        }
    }
    if (moby->f20 == 3) {
        gs = D_001A4BE0;
        *(s32 *)(*(u8 **)(gs + 0x25C0) + 0x9C) = -1;
        func_003C7C38(*(u8 **)(gs + 0x25C0));
    }
    saved = *(vu0_v4 *)cam;
    yaw = (float *)(cam - 0x20C0);
    accel = *(float *)(cam + 0x5D8);
    hero = D_001D52FC;
    func_0038D5B0((u8 *)body, (u8 *)moby + 0xC0);
    if (body->f138 < 0.0f) {
        reverse = 1;
    }
    hit[1] = moby->f10;
    for (i = 0; i < 4; i++) {
        qzero(&((vu0_v4 *)((u8 *)p + 0x660))[i]);
    }
    grip = prm->fC;
    if (moby->f20 == 2) {
        heading = *yaw;
        t = saved.x * accel * prm->f18;
        if (body->f128 != 0) {
            t = t * 0.15f;
        }
        if (reverse) {
            *yaw = func_0038DB00(moby->fF0.z, t * 0.017453292f * 0.020000001f);
        } else {
            *yaw = func_0038DAB8(moby->fF0.z, t * 0.017453292f * 0.020000001f);
        }
        if ((*(s32 *)(hero + 0x1A0) & 0x40) && !(p->f710 & 8)) {
            p->f78C += 1;
            slide = prm->f30;
            drift = prm->f34;
            if ((D_001D545C == 0x15CC || D_001D545C == 0xBC2 || D_001D545C == 0x18) &&
                ((*(s32 *)(hero + 0x1A0) & 4) || (p->f710 & 2))) {
                if ((*(s32 (*)(void *))func_0038CB00)((u8 *)p + 0x71E) != 0) {
                    p->f710 &= ~2;
                }
                grip = prm->f10;
                slide *= 2.0f;
            }
            if (*(s32 *)(hero + 0x1A0) & 4) {
                grip *= 0.8f;
            }
            if (p->f713 != 0) {
                slide = 0.12f;
                drift = 0.1f;
                grip = 23.5f;
            }
            func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, grip * 0.020000001f, slide * 1.44f, drift * 1.44f,
                              prm->f2C * 0.00040000002f);
        } else {
            p->f78C -= 2;
        }
        fl = p->f710;
        if (!(fl & 1) && (*(s32 *)(hero + 0x1A0) & 4) && fabs_asm(saved.x) > 0.05f) {
            p->f710 = fl | 1;
            p->f71C = 0;
            p->f70C = moby->fF0.z;
        }
        fl = p->f710;
        if ((((*(s32 *)(hero + 0x1A0) & 0x80) && !(fl & 8)) || ((fl & 8) && body->f138 > 0.0f)) &&
            body->f128 == 0) {
            if (body->f138 <= 0.0f) {
                func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, prm->f14 * 0.020000001f,
                                  prm->f3C * 1.44f, prm->f40 * 1.44f,
                                  prm->f38 * 0.00040000002f);
            } else if ((*(s32 *)(hero + 0x1A0) & 0x40) && !(p->f710 & 8)) {
                func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, prm->fC * 0.6f * 0.020000001f,
                                  prm->f30 * 1.44f, prm->f34 * 1.44f,
                                  prm->f2C * 0.00040000002f);
            } else {
                func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, 0.0f, prm->f54 * 1.44f,
                                  prm->f58 * 1.44f, prm->f50 * 0.00040000002f);
            }
        }
        if (!(*(s32 *)(hero + 0x1A0) & 0xC0)) {
            func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, 0.0f, prm->f48 * 1.44f,
                              prm->f4C * 1.44f, prm->f44 * 0.00040000002f);
        }
    } else if (body->f128 == 0) {
        func_L01_004482A0((u8 *)body + 0x138, (u8 *)p + 0x6D4, 0.0f, prm->f54 * 1.44f,
                          prm->f58 * 1.44f, prm->f50 * 0.00040000002f);
    }
    if (body->f138 < 0.0f) {
        reverse = 1;
        ratio = -body->f138;
    } else {
        ratio = body->f138;
    }
    sp = body->f138;
    if ((!reverse && sp < 0.0015f) || (moby->f20 != 2 && fabs_asm(sp) < 0.0025f)) {
        ratio = 0.0f;
        body->f138 = ratio;
    }
    top = ratio / (grip * 0.020000001f);
    if (top > 1.0f) {
        top = 1.0f;
    }
    if (moby->f20 != 2) {
        lim = prm->f70;
    } else if (body->f128 != 0) {
        lim = prm->f74;
    } else {
        t = func_L01_004451A8(fabs_asm(saved.x));
        if (p->f710 & 1) {
            p->f71C += 1;
            lim = func_003C4088(prm->f70, prm->f74, t);
        } else if (p->f71A < 17 && p->f700 < prm->f80) {
            lim = prm->f7C;
        } else if (top > 0.5f) {
            lim = func_003C4088(prm->f70, prm->f78, t);
        } else {
            lim = prm->f70;
        }
    }
    t = func_0038DBA0(moby->fF0.z, func_0038D160(body->fC0.x, body->fC0.y));
    if (lim < p->f6D8) {
        func_003C4138(speed, lim, p->f700 * 5.0f * 1.44f);
    } else {
        func_003C4138(speed, lim, p->f700 * 1.44f);
    }
    steer = prm->f1C * 1.44f;
    g = prm->f20 * 1.44f;
    if ((p->f710 & 1) && (float)p->f71C > 17.0f &&
        (body->f12A >= 22 || top < 0.5f || prm->f70 * 0.15f <= p->f6D8)) {
        t = func_0038DBA0(moby->fF0.z, p->f70C);
        fl = p->f710 & ~1;
        p->f710 = fl;
        if (p->f71C >= 9 && t > 0.43633232f) {
            p->f710 = fl | 2;
            p->f71E = 25;
        }
    }
    dir = func_003C4088(prm->f4 * 0.017453292f * 0.020000001f,
                        prm->f0 * 0.017453292f * 0.020000001f, top);
    cl = (1.0f - top) + 1.0f;
    if (cl > 1.9f) {
        cl = 1.9f;
    }
    steer *= cl;
    if (reverse) {
        dir *= 0.5f;
        steer *= 0.5f;
    }
    th = prm->f8 * 0.020000001f;
    if (ratio < th) {
        t = ratio / th;
        mn = 0.25f;
        if (p->f714 != 0) {
            mn = 0.7f;
        }
        if (t < mn) {
            t = mn;
        }
        t = t * t;
        dir *= t;
    }
    if (p->f710 & 1) {
        dir *= 1.15f;
        steer *= 1.15f;
    }
    if (dir < 0.00034906587f) {
        dir = 0.00034906587f;
    }
    func_003C4138(turn, dir, 0.0069813174f);
    if (moby->f20 == 2) {
        if (body->f128 != 0) {
            if (heading == *yaw) {
                body->fD8 -= body->fD8 * 0.020000001f;
                if (fabs_asm(body->fD8) < 0.001f) {
                    body->fD8 = 0.0f;
                }
                moby->fF0.z = func_0038DAB8(moby->fF0.z, body->fD8);
            } else {
                t = body->fD8;
                func_L01_00448728((u8 *)moby + 0xF8, &t, 0, *yaw, steer, g, p->f6F8);
                if (t != 0.0f) {
                    body->fD8 = t;
                }
            }
        } else {
            func_L01_00448728((u8 *)moby + 0xF8, (float *)((u8 *)body + 0xD8), 0, *yaw, steer, g, p->f6F8);
        }
    } else {
        body->fD8 -= body->fD8 * 0.020000001f;
        if (fabs_asm(body->fD8) < 0.005f) {
            body->fD8 = 0.0f;
        }
        moby->fF0.z = func_0038DAB8(moby->fF0.z, body->fD8);
    }
    vec_sub_ab((u8 *)body + 0xC0, (u8 *)body + 0xC0, (u8 *)p + 0x6A0);
    t = 0.0f;
    if (body->f128 != 0) {
        hd = func_0038D160(body->fC0.x, body->fC0.y);
    } else {
        t = -moby->fF0.y;
        if (reverse) {
            hd = func_0038DAB8(moby->fF0.z, 3.1415927f);
        } else {
            hd = moby->fF0.z;
        }
    }
    func_00382760(&tmp, ratio, hd, t);
    func_0038CE20(&tmp, &tmp, p->f6D8);
    vec_add_ab((u8 *)body + 0xC0, (u8 *)body + 0xC0, &tmp);
    if (body->f128 != 0) {
        hd = 9.0f;
        if (p->f713 == 0) {
            hd = prm->f24;
        }
        body->fC0.z -= hd * 0.00040000002f;
        func_L01_0040E728(vel, vel, ratio);
    } else {
        body->fC0.z -= prm->f28 * 0.00040000002f;
        if (body->fC0.z < prm->f28 * -3.0f * 0.020000001f) {
            body->fC0.z = prm->f28 * -3.0f * 0.020000001f;
        }
        func_L01_0040E6B8(vel, vel, ratio);
    }
    p->f620 = body->fC0;
    p->f6A0 -= p->f6A0 * 0.07000001f;
    if (fabs_asm(p->f6A0) < 0.001f) {
        p->f6A0 = 0.0f;
    }
    p->f6A4 -= p->f6A4 * 0.07000001f;
    if (fabs_asm(p->f6A4) < 0.001f) {
        p->f6A4 = 0.0f;
    }
    p->f6A8 -= p->f6A8 * 0.07000001f;
    if (fabs_asm(p->f6A8) < 0.001f) {
        p->f6A8 = 0.0f;
    }
    vec_add_ab((u8 *)body + 0xC0, (u8 *)body + 0xC0, (u8 *)p + 0x6A0);
    n = func_003D4D00(pos, 0, (u8 *)moby, 0, 4.0f);
    lp = D_L09_001ED940;
    for (i = 0; i < n; i++) {
        if (func_003C4B50(lp[i]) != 0 && func_L01_0040E548(lp[i] + 0x10, pos) < 4.0f) {
            push[0] = func_0038D098(moby->fF0.z) * 0.2f;
            push[1] = func_0038D0B0(moby->fF0.z) * 0.2f;
            push[2] = 0.0f;
            func_L01_00446A70(lp[i], (u8 *)moby, 0x10000, pos, push, 1.0f);
        }
    }
    p->f714 = 0;
    p->f7AF = 0;
    p->f7AF |= func_L09_003C8740((u8 *)moby, pos, vel, hit, &contact, 0, &probe[0], fabs_asm(body->f138), 0.2f, 1.5f);
    p->f7AF |= func_L09_003C8740((u8 *)moby, pos, vel, hit, &contact, 1, &probe[1], fabs_asm(body->f138), 0.2f, 1.5f) << 1;
    p->f7AF |= func_L09_003C8740((u8 *)moby, pos, vel, hit, &contact, 2, &probe[2], fabs_asm(body->f138), 0.2f, 1.5f) << 2;
    p->f7AF |= func_L09_003C8740((u8 *)moby, pos, vel, hit, &contact, 3, &probe[3], fabs_asm(body->f138), 0.2f, 1.5f) << 3;
    vec_add_ab((u8 *)moby + 0x10, (u8 *)moby + 0x10, (u8 *)body + 0xC0);
    func_L09_003C8158(p);
    if (body->f128 != 0) {
        if (!reverse) {
            func_0038CE20(&tmp, &D_L09_001D9B60, -0.0015f);
            vec_add_ba((u8 *)p + 0x660, (u8 *)p + 0x660, &tmp);
            vec_add_ab((u8 *)p + 0x670, (u8 *)p + 0x670, &tmp);
        }
        if (++body->f12A >= 18) {
            p->f71A = 0;
        }
    } else {
        if (++p->f71A > 1000) {
            p->f71A = 1000;
        }
        if (body->f12A >= 26) {
            p->f700 = prm->f84;
        }
        func_003C4138((float *)((u8 *)p + 0x700), prm->f80, prm->f88 * 0.020000001f);
        body->f12A = 0;
        p->f6DC = moby->f10.z;
    }
    for (i = 0; i < 4; i++) {
        vec_sub_ba(&tmp, &((f32 *)D_L09_001DE8D0)[i * 4], D_L09_001DE950);
        func_0038CE90(&delta, (vu0_v4 *)((u8 *)p + 0x660) + i, &tmp);
        p->f650 = func_0038DAB8(p->f650, delta.x);
        p->f654 = func_0038DAB8(p->f654, delta.y);
        p->f658 = func_0038DAB8(p->f658, delta.z);
    }
    p->f650 -= p->f650 * 0.40000004f;
    if (fabs_asm(p->f650) < 0.0005f) {
        p->f650 = 0.0f;
    }
    p->f654 -= p->f654 * 0.40000004f;
    if (fabs_asm(p->f654) < 0.0005f) {
        p->f654 = 0.0f;
    }
    p->f658 -= p->f658 * 0.20000002f;
    if (fabs_asm(p->f658) < 0.0005f) {
        p->f658 = 0.0f;
    }
    moby->fF0.x = func_0038DAB8(moby->fF0.x, p->f650);
    if (fabs_asm(moby->fF0.x) > 0.9f) {
        if (moby->fF0.x < -0.9f) {
            moby->fF0.x = -0.9f;
            if (p->f650 < 0.0f) {
                p->f650 = 0.0f;
            }
        } else if (moby->fF0.x > 0.9f) {
            moby->fF0.x = 0.9f;
            if (p->f650 > 0.0f) {
                p->f650 = 0.0f;
            }
        }
    }
    moby->fF0.y = func_0038DAB8(moby->fF0.y, p->f654);
    if (fabs_asm(moby->fF0.y) > 0.9f) {
        if (moby->fF0.y < -0.9f) {
            moby->fF0.y = -0.9f;
            if (p->f654 < 0.0f) {
                p->f654 = 0.0f;
            }
        } else if (moby->fF0.y > 0.9f) {
            moby->fF0.y = 0.9f;
            if (p->f654 > 0.0f) {
                p->f654 = 0.0f;
            }
        }
    }
    moby->fF0.z = func_0038DAB8(moby->fF0.z, p->f658);
    if (moby->f20 == 2) {
        cv = (vu0_v4 *)(D_001A4BE0 + 0x80);
        gs = D_001A4BE0;
        cv[0] = moby->f10;
        cv[1] = moby->fF0;
        *(vu0_v4 *)(*(u8 **)(gs + 0x25C0) + 0x10) = moby->f10;
        *(vu0_v4 *)(*(u8 **)(gs + 0x25C0) + 0xF0) = moby->fF0;
        *(vu0_v4 *)(gs + 0xD0) = moby->f10;
        *(float *)(gs + 0xD8) += 0.5f;
    }
    if (p->f7B0 != -1) {
        q = ((Moby *)((Moby *)D_L09_001E009C)[p->f7B0].f68)->f54;
        if (q != 0) {
            q->f98 = 0;
        }
    }
    if (moby->f20 == 3) {
        gs = D_001A4BE0;
        *(s32 *)(*(u8 **)(gs + 0x25C0) + 0x9C) = 0;
        func_003C7C38(*(u8 **)(gs + 0x25C0));
    }
    for (i = 0; i < 7; i++) {
        if (list[i] != -1) {
            ((Moby *)D_L09_001E009C)[list[i]].f98 = 0;
        }
    }
}
/* localdecomp:end func_L09_003C92E0 */
