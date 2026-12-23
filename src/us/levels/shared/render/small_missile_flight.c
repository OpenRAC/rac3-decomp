#include "common.h"

/* NTSC-U counterpart of func_L01_00343BD8 (src/levels/shared/L01_00342938.c): age 0x33 -> 0x3D and 0xD -> 0x10,
   0.02 -> 1/60, accel no longer scaled by 1.44, steering 0.036/0.24 -> 0.03/0.2 */
#include "vu0.h"

extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *out, void *in, f32 s);

/* localdecomp:start func_L01_00343330 */
typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 trail[4];      /* 0x10..0x4F: position history, newest first */
    u8 *target;           /* 0x50 */
    s32 unk_54;           /* 0x54 */
    f32 wander_a;         /* 0x58 */
    f32 wander_b;         /* 0x5C */
    f32 speed;            /* 0x60 */
    f32 phase64;          /* 0x64 */
    f32 max_speed;        /* 0x68 */
    s16 light;            /* 0x6C (low half: puff counter) and 0x6E (light handle) */
    s16 light_h;
    f32 accel;            /* 0x70 */
    f32 unk_74;           /* 0x74 */
    u8 rgba[4];           /* 0x78 */
    u8 search;            /* 0x7C */
    u8 trail_timer;       /* 0x7D */
    u16 life;             /* 0x7E */
    u8 weave;             /* 0x80 */
    u8 unk_81;            /* 0x81 */
    u8 pad82[2];
    f32 weave_phase;      /* 0x84 */
    f32 weave_rate;       /* 0x88 */
} Missile_00343BD8;
typedef struct { s32 v[2]; } Tex_00343BD8;
typedef struct { vu0_v4 dir; u8 *source; s32 w14; u8 b18; u8 b19; u16 h1A; f32 f1C; s32 w20; } Hit_00343BD8;
typedef union {
    struct { vu0_v4 a; vu0_v4 aim; vu0_v4 dir; } v;
    struct { vu0_v4 a; Hit_00343BD8 hit; } h;
    struct { vu0_v4 a; Tex_00343BD8 pair; } t;
} Info_00343BD8;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
extern vu0_q D_001A4C60;
extern s32 D_L01_001DB02C;
extern u8 *D_L01_001EAA98[];
extern u8 D_L01_001EAAB0[];
extern s32 D_001A71A0[];
extern s16 D_001A4F48[];
extern Tex_00343BD8 D_L01_001DD320_00343330 __attribute__((section(".data")));
extern u8 D_001A4BE0[];
typedef struct { u8 pad[0x25C0]; u8 *player; } Hero_00343BD8;
extern u8 *D_L01_001EEB00[];
extern s32 func_0013D3E0(void);
extern void func_L01_004C4928(s32);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_00388398(void *);
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_004C6FD8(void *, void *);
extern s32 func_003CF790(void *, s32, f32, void *, s32);
extern s32 func_L01_004C46A8(s32, u8 *);
extern void func_L01_004C4640(s32, u8 *, s32);
extern s32 func_L01_003F9498(f32, void *, s32, u8 *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern void func_L01_00443840(void *, void *);
extern void func_L01_0034BF98(u8 *, s32, u8 *);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004488B8(void *, void *, s32, f32, f32);
extern void func_L01_0044E010(void *, void *, s32);
extern void func_L01_0044E068(void *, void *);
extern u8 *func_0037E0B8(void *);
extern void func_L01_00449148(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 func_L01_0040C018(void *, void *);
extern s32 func_L01_004C7670(void);
extern u8 *func_L01_0046FB00(u8 *, u8 *, s32, s32, s32, f32);
extern void func_L01_004C4AB8(s32);
extern void func_L01_004C49E8(s32);
extern void func_L01_004C4AD8(s32, void *, s32);
extern void func_L01_004026A0(void (*)(void *), void *);
extern void func_L01_003443C0(char *);

void func_L01_00343330(u8 *self) {
    Missile_00343BD8 *v = *(Missile_00343BD8 **)(self + 0x68);
    vu0_v4 oldpos;
    vu0_v4 vA0 = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 vB0 = { -0.3f };
    vu0_v4 tmpC0;
    Info_00343BD8 info;
    s32 tmp110, tmp114, tmp118;
    s32 k, hit, flag;
    f32 d, len, travelled;

    vB0.w = 1.0f;
    func_L01_004C4928((s32)self);
    *(u16 *)(self + 0x96) += 1;
    switch (self[0x20]) {
    case 0: {
        s32 r;
        self[0x20] = 1;
        r = func_0013D3E0();
        v->phase64 = 0.0f;
        v->light = r % 2;
        func_00388830(self + 0xC0, v, 1.0f);
        func_00388758(self + 0xD0, self + 0xC0, &vA0);
        func_00388830(self + 0xD0, self + 0xD0, 1.0f);
        func_00388758(self + 0xE0, self + 0xD0, self + 0xC0);
        func_003888C8(&vB0, &vB0, self + 0xC0);
        func_L01_004C6EC8(self + 0x10, self + 0x10);
        func_L01_004C6FD8(v, v);
        vec_add_ab(&vB0, &vB0, self + 0x10);
        func_00388830(&tmpC0, &vB0, 0.01f);
        v->trail[0] = vB0;
        for (k = 1; k < 4; k++) {
            vec_add_ab(&v->trail[k], &v->trail[k - 1], &tmpC0);
        }
        v->trail_timer = 2;
    }
    case 1:
    /* 343D7C: per-frame update */
    v->phase64 = v->phase64 - 0.1f;
    if (v->phase64 <= -8.0f) {
        v->phase64 = v->phase64 + 8.0f;
    }
    if (v->target != 0) {
        if (v->search == 0) {
            if ((s8)v->target[0x20] < 0 || *(s32 *)(v->target + 0x98) == 0 || v->target == self) {
                v->target = 0;
            }
            if (v->target == 0) {
                s32 cnt, i;
                if (v->weave != 0 && *(u16 *)(self + 0x96) >= 0x3D) {
                    cnt = func_003CF790(self + 0x10, 0, 30.0f, self, 0);
                } else {
                    cnt = func_003CF790(self + 0x10, 0, 15.0f, self, 0);
                }
                for (i = 0; i < cnt; i++) {
                    u8 *obj = D_L01_001EEB00[i];
                    s16 cls;
                    if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
                        continue;
                    }
                    cls = *(s16 *)(obj + 0xAA);
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (obj == ((Hero_00343BD8 *)D_001A4BE0)->player) {
                        continue;
                    }
                    if ((*(u8 **)(obj + 0x24))[0x46] != 5) {
                        continue;
                    }
                    if (func_L01_004C46A8((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj) != 0) {
                        func_L01_004C4640((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj, 0xC8);
                        v->target = obj;
                        break;
                    }
                }
            }
        }
    }
    oldpos = *(vu0_v4 *)(self + 0x10);
    func_00388830(self + 0xC0, v, 1.0f);
    func_00388758(self + 0xD0, self + 0xC0, &vA0);
    func_00388830(self + 0xD0, self + 0xD0, 1.0f);
    func_00388758(self + 0xE0, self + 0xD0, self + 0xC0);
    if (v->weave != 0) {
        f32 k1 = 0.017453292f;
        len = func_00388770(v);
        info.v.a = *(vu0_v4 *)(self + 0xC0);
        v->weave_phase = func_00389380(v->weave_phase, v->weave_rate * k1);
        func_00389158(v, &info.v.a, self + 0xD0, v->weave_phase * k1);
        func_00389158(v, v, self + 0xE0, v->weave_phase * k1);
        func_00388830(v, v, len);
    }
    vec_add_ba(self + 0x10, self + 0x10, v);
    tmp110 = v->life;
    if (func_00388398(&tmp110) != 0) {
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    v->life = (u16)tmp110;
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f
        || *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f
        || *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
        self[0x20] = 2;
        *(vu0_v4 *)(self + 0x10) = oldpos;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    vB0.x = -0.3f; vB0.y = 0.0f; vB0.z = 0.0f; vB0.w = 1.0f;
    func_003888C8(&vB0, &vB0, self + 0xC0);
    vec_add_ab(&vB0, &vB0, self + 0x10);
    func_L01_004C6EC8(&vB0, &vB0);
    *(f32 *)(self + 0xD4) *= 0.5f;
    *(f32 *)(self + 0xE8) *= 0.5f;
    hit = 0;
    if (v->weave != 0) {
        if (*(u16 *)(self + 0x96) >= 0x10) {
            if (func_L01_003F9498(0.25f, self + 0x10, 0x10, self) != 0) {
                hit = 1;
            } else {
                hit = func_003CE740(&oldpos, self + 0x10, 0x10, self, 0) != 0;
            }
            if (hit && D_L01_001EAA98[0] != 0) {
                u16 hc = *(u16 *)(D_L01_001EAA98[0] + 0xAA);
                s16 cls;
                /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
                if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (func_L01_003F9498(0.25f, self + 0x10, 0x10, self) != 0) {
            hit = 1;
        } else {
            hit = func_003CE740(&oldpos, self + 0x10, 0x10, self, 0) != 0;
        }
        if (hit && D_L01_001EAA98[0] != 0) {
            u16 hc = *(u16 *)(D_L01_001EAA98[0] + 0xAA);
            s16 cls;
            /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
            if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = func_003CF790(self + 0x10, 0, 1.0f, self, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = *(u16 *)(D_L01_001EEB00[i] + 0x34);
            s16 cls;
            f32 dmg;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = *(s16 *)(D_L01_001EEB00[i] + 0xAA);
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            dmg = v->unk_74;
            if (v->weave != 0) {
                func_L01_00443628(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else if (v->unk_81 != 0) {
                func_L01_00443628(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else {
                func_L01_00443628(&info.h.hit, self, 0x110000, v, dmg);
            }
            info.h.hit.b18 = 5;
            info.h.hit.b19 = 3;
            info.h.hit.h1A = *(u16 *)(self + 0xAA);
            func_L01_00443840(D_L01_001EEB00[i], &info.h.hit);
            if (v->weave == 0) {
                func_L01_0034BF98(D_L01_001EEB00[i], 0xA2, *(u8 **)(self + 0xB8));
            }
        }
        if (v->weave != 0) {
            func_0039FE80(0, 0, self);
            func_L01_0032FE90(D_L01_001EAAB0, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            func_L01_004488B8(self, D_L01_001EAAB0, 0, 1.0f, 13.0f);
        }
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (v->max_speed < v->speed) {
            s = v->max_speed * 0.016666668f;
        } else {
            s = v->speed * 0.016666668f;
        }
        func_00388830(v, v, s);
    }
    v->speed = v->speed + v->accel;
    if (v->target != 0) {
        u8 *r = func_0037E0B8(v->target);
        func_L01_0044E010(v->target, &info.v.a, 1);
        /* FAKEMATCH: extra temporary; the snapshot of D_L01_001D673C only changes gcse's table size */
        flag = D_L01_001D673C;
        if (r != 0 && flag == 0) {
            func_003886E8(&info.v.aim, v->target + 0xE0, *(f32 *)(r + 0x10));
            vec_add_ab(&info.v.aim, &info.v.aim, v->target + 0x10);
        } else if (flag != 0) {
            func_L01_0044E068(self, &info.v.dir);
            func_00388830(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, v->target + 0x10);
        } else {
            info.v.aim = *(vu0_v4 *)(v->target + 0x10);
        }
        d = func_003887C8(self + 0x10, &info.v.aim);
        if (v->rgba[3] != 0) {
            if (d < 1.5f) {
                d = 0.0f;
            }
        } else if (d < 0.25f) {
            d = 0.0f;
        }
        if (D_L01_001D673C == 0 && D_L01_001D6740 == 0 && D_001A4F48[0] == 0) {
            info.v.aim.y += func_00388978(v->wander_b) * (d * 0.749f > 0.749f ? 0.749f : d * 0.749f);
            info.v.aim.x -= func_00388960(v->wander_b) * (d * 0.751f > 0.751f ? 0.751f : d * 0.751f);
            info.v.aim.z += (func_00388978(v->wander_a) + 1.0f) * (d * 0.5f > 0.5f ? 0.5f : d * 0.5f);
        }
        if (v->rgba[3] != 0) {
            func_L01_00449148(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 1.0f);
        } else {
            func_L01_00449148(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.03f, 0.2f, 0.0f, 0.25f);
        }
    }
    travelled = func_003887C8(self + 0x10, &oldpos);
    info.v.a.w = -1.0f;
    tmp114 = v->rgba[2];
    if (func_00388398(&tmp114) != 0 || v->rgba[2] == 0) {
        info.t.pair = D_L01_001DD320_00343330;
        if (!(v->weave != 0 && func_L01_0040C018(self + 0x10, &D_001A4C60) > 900.0f) && func_L01_004C7670() == 0) {
            func_L01_0046FB00(self, (u8 *)&info.v.a, info.t.pair.v[v->light % 2], v->rgba[0], v->rgba[1], travelled * 0.5f);
        }
        v->light = v->light + 1;
    }
    v->rgba[2] = (u8)tmp114;
    v->wander_b = func_00389380(v->wander_b, func_0037E250(0.01f, 0.1f));
    v->wander_a = func_003893C8(v->wander_a, func_0037E250(0.025f, 0.25f));
    tmp118 = v->trail_timer;
    if (D_L01_001DB02C != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &v->trail[k];
            p[0] = p[-1];
            func_L01_004C6EC8(p, p);
        }
        v->trail[0] = vB0;
    } else if (func_00388398(&tmp118) != 0) {
        for (k = 3; k > 0; k--) {
            v->trail[k] = v->trail[k - 1];
        }
        v->trail[0] = vB0;
        tmp118 = 2;
    }
    v->trail_timer = (u8)tmp118;
    break;
    case 2:
        func_L01_004C4AB8(v->light_h);
        func_L01_004C49E8(D_001A71A0[0]);
        func_003BD360((void *)self);
        return;
    }
    if (self != 0 && self[0x20] != 0xFE && self[0x20] != 0xFD) {
        func_L01_004C6EC8(self + 0x10, self + 0x10);
        func_L01_004C6FD8(v, v);
        func_L01_004C4AD8(v->light_h, v, 0);
    }
    func_L01_004026A0((void (*)(void *))func_L01_003443C0, self);
    /* FAKEMATCH: 25 empty asm statements only raise gcse's insn count (expression hash table 451 -> 463 buckets),
       so PRE makes &vB0's reaching register first and its spill slot is 0x11C as retail */
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
    __asm__ volatile("");
}
/* localdecomp:end func_L01_00343330 */
