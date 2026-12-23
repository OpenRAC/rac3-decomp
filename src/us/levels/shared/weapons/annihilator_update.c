#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0036D5A0 */
/* Annihilator update with NTSC-U lock-on and flash timing. */
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x6F0 - 0x90];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *last_lockon;           /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 i16B0;                 /* 0x16B0 */
    u8 pad_16B4[0x16D4 - 0x16B4];
    s32 i16D4;                 /* 0x16D4 */
    s32 i16D8;                 /* 0x16D8 */
    u8 pad_16DC[0x25C0 - 0x16DC];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_0036E578;
typedef struct {
    f32 timer;                 /* 0x00 */
    u8 pad_4[0xC - 4];
    f32 spin;                  /* 0x0C */
    u8 *target;                /* 0x10 */
    s32 lose_wait;             /* 0x14 */
    f32 radius;                /* 0x18 */
    s16 light;                 /* 0x1C */
    s16 flash;                 /* 0x1E */
    u8 *last;                  /* 0x20 */
    s32 lock_wait;             /* 0x24 */
    s32 aiming;                /* 0x28 */
    s32 rumble;                /* 0x2C */
} Vars_0036E578;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0036E578;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } Light_0036E578;
extern Hero_0036E578 D_001A4BE0_0036E578;
extern u8 *D_001D52FC;
extern u8 D_00142A60[];
extern u8 D_001425C0[];
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } Hit_0036C828;
extern Hit_0036C828 D_L01_001EAA80;
extern s32 D_L01_001D6694;
extern s32 D_L01_001E1DA4_0036D5A0;
extern u8 D_L01_002B39C0[];
extern Row_0036E578 D_L01_002C5640_0036E578[];
extern u8 *D_L01_001EEB00[];
extern Light_0036E578 D_L01_001F1BC0[];
extern vu0_v4 D_L01_001E2A40_0036E578;

void func_L01_0036D5A0(u8 *self)
{
    extern void func_L01_0036CEF8(u8 *);
    extern void func_L01_0036D168(u8 *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_003BDA38(void *, s32, void *);
    extern s32 func_L01_0040BB20(void *);
    extern void func_L01_004FC518(s32, s32);
    extern void func_L01_00441E00(u8 *, s32, s32, s32, s32);
    extern u32 func_L01_004C7588(f32, f32);
    extern void func_L01_003F4D78(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern u8 *func_L01_0044D930(void *, void *, f32, f32, f32, f32, f32, s32);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_00388398(void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_L01_004C74C0(void *, void *, s32);
    extern void func_003BE4F0(void *, s32, s32, s32);
    extern s32 func_L01_0050D8F8(s32, s32);
    extern s32 func_003CF790(void *, s32, void *, s32, f32);
    extern s32 func_003BF5E0(void *);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *, s32);
    extern s32 func_L01_0050DA08(s32);
    extern void func_L01_003F0338(s32, s32);
    extern s32 func_L01_00421F08(void *, f32, f32, f32, f32, f32);
    extern void func_003883C8(void *);
    extern void func_L01_00421FE0(s32);
    extern void func_L01_0036E150(u8 *);
    Vars_0036E578 *v;
    u8 *target;
    u8 *info;
    u8 *c;
    s32 i;
    s32 n;
    s32 can_fire;
    f32 d;
    f32 cone;
    f32 cone2;
    f32 cr;
    f32 cg;
    f32 cb;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 w;
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 off2;

    v = *(Vars_0036E578 **)(self + 0x68);
    if (self[0x20] == 0) {
        self[0x20] = 1;
        v->light = -1;
        v->lock_wait = 5;
        v->rumble = -1;
        v->flash = 0;
        v->target = 0;
        v->last = 0;
        v->aiming = 0;
    }
    if ((D_L01_002C5640_0036E578 + D_001425C0[0x3F])->kind >= 2)
        D_00142A60[0x3F] |= 2;
    if ((D_L01_002C5640_0036E578 + D_001425C0[0x3F])->kind >= 3)
        D_00142A60[0x3F] |= 0x20;
    func_L01_0036CEF8(self);
    func_L01_0040BB20(&v->timer);
    if (D_001A4BE0_0036E578.state == 1)
        func_L01_004FC518(0x1D, 1);
    if (self[0x42] == self[0x43] && (self[0x60] & 2))
        func_L01_00441E00(self, 1, 0, 2, 0);
    if (D_001A4BE0_0036E578.lockon_target != 0)
        D_001A4BE0_0036E578.last_lockon = D_001A4BE0_0036E578.lockon_target;
    {
        u8 kind = (D_L01_002C5640_0036E578 + D_001425C0[0x3F])->kind;
        if (kind == 2)
            *(s16 *)(self + 0x7C) = 3;
        else if (kind == 1)
            *(s16 *)(self + 0x7C) = kind;
        else if (kind >= 3)
            *(s16 *)(self + 0x7C) = 7;
    }
    if ((D_001A4BE0_0036E578.state == 0x1D && (*(u16 *)(D_001A4BE0_0036E578.moby + 0x34) & 1)) ||
        D_001A4BE0_0036E578.i16B0 != 0) {
        if (v->aiming == 0) {
            v->target = 0;
            v->lock_wait = 5;
        }
        v->aiming = 1;
        func_L01_003F4D78(0, self, func_L01_004C7588(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = 0.06981317f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_003886E8(&a, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            a = *p;
        }
        func_003886E8(&b, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    } else {
        D_001A4BE0_0036E578.i16D4 = 0;
        D_001A4BE0_0036E578.i16D8 = 0;
        v->aiming = 0;
        cone = 0.31415927f;
        cone2 = 0.29670596f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_003886E8(&a, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            a = *p;
        }
        func_003886E8(&b, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    }
    target = func_L01_0044D930(&b, &a, cone, cone2, 30.0f, cone, cone, 1);
    if (v->target != 0) {
        info = func_0037E0B8(v->target);
        c = v->target;
        if (c == 0 || c[0x20] == 0xFE || c[0x20] == 0xFD || *(u8 **)(c + 0x24) == 0 ||
            (*(u8 **)(c + 0x24))[0x46] != 5 || (info != 0 && *(f32 *)info <= 0.0f) || c[0x31] == 0 ||
            D_001A4BE0_0036E578.h2874 != 0) {
            v->target = 0;
            v->lock_wait = 5;
        } else if (target != v->target) {
            if (func_00388398(&v->lose_wait) != 0) {
                v->target = 0;
                v->lock_wait = 5;
            }
        } else {
            v->lose_wait = 5;
            if (D_001A4BE0_0036E578.i16B0 == 0) {
                d = func_003887C8(&D_L01_001E2A40_0036E578, target + 0x10) / 150.0f;
                func_L01_004C74C0(&w, target, 0);
                v->spin = func_00389380(v->spin, 0.034906585f);
                func_L01_003F4D78(0, self, 0xFF0FFF0F, &w, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -v->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            D_001A4BE0_0036E578.last_lockon = target;
        }
    } else if (target == v->last) {
        if (func_00388398(&v->lock_wait) != 0) {
            v->target = target;
            v->lose_wait = 5;
            {
                u8 *ri = func_0037E0B8(target);
                if (ri == 0)
                    v->radius = 0.1f;
                else
                    v->radius = *(f32 *)(ri + 0x10);
            }
        }
    } else {
        v->lock_wait = 5;
    }
    v->last = target;
    target = v->target;
    can_fire = 1;
    if (D_001A4BE0_0036E578.state == 0x1D) {
        if (func_00388398(&D_001A4BE0_0036E578.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0_0036E578.aiming_fire_wait = 40;
    }
    if (D_L01_001D6694 != 2 && v->timer == 0.0f && D_001A4BE0_0036E578.no_firing == 0 && self[0x42] < 2 &&
        D_001A4BE0_0036E578.i1220 >= 28 &&
        ((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
         ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self[0x43] == 0)
            func_003BE4F0(self, 1, 0, 4);
        if (func_L01_0050D8F8(-1, 1)) {
            D_L01_001E1DA4_0036D5A0 = 1;
            if (target == 0) {
                func_003886E8(&pos, self + 0xD0, -1.0f);
                vec_add_ab(&pos, &pos, self + 0x10);
                func_003886E8(&off, self + 0xC0, 0.275f);
                vec_add_ab(&pos, &pos, &off);
                n = func_003CF790(&pos, 1, D_001A4BE0_0036E578.moby, 0, 1.0f);
                if (n != 0) {
                    for (i = 0; i < n; i++) {
                        u8 *m = D_L01_001EEB00[i];
                        u8 *mi = func_0037E0B8(m);
                        u8 *t;
                        if (m[0x31] != 0 && *(s16 *)(m + 0x32) > 0 && m != 0 && m[0x20] != 0xFE &&
                            m[0x20] != 0xFD && *(s16 *)(m + 0xAA) != 0xC87 && *(s16 *)(m + 0xAA) != 0xECC &&
                            *(s16 *)(m + 0xAA) != 0x1D61 && *(s16 *)(m + 0xAA) != 0x1BAE && mi != 0 &&
                            (0.0f < *(f32 *)mi || func_003BF5E0(m) != 0)) {
                            t = *(u8 **)(m + 0x24);
                            if (t == 0 || t[0x46] != 5) {
                                target = D_L01_001EAA80.hit;
                                v->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            v->flash = 15;
            func_L01_0036D168(self);
            func_0039FE80(0, 0, self);
            func_L01_0036E150(self);
            func_L01_004E6A08(-1);
            func_003BE4F0(self, 2, 0, 0);
            if ((D_L01_002C5640_0036E578 + D_001425C0[0x3F])->kind >= 4)
                *(f32 *)(self + 0x48) = 2.0f;
            v->rumble = func_L01_003F0118(D_L01_002B39C0, 0);
            v->timer = 1.0f / (D_L01_002C5640_0036E578 + D_001425C0[0x3F])->rate;
        } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0_0036E578.fire_button) || D_L01_001E1DA4_0036D5A0 == 1) {
            func_0039FE80(1, 0, self);
            D_L01_001E1DA4_0036D5A0 = 0;
        }
        if (!(((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
               ((*(s32 *)(D_001D52FC + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
              func_L01_0050DA08(-1) && D_001A4BE0_0036E578.b25E9 != 0) &&
            v->rumble >= 0) {
            func_L01_003F0338(v->rumble, 0);
            v->rumble = -1;
        }
    }
    if (self[0x42] != 2 && v->flash > 0) {
        n = v->flash;
        if (n > 12) {
            f32 t = (f32)(15 - n);
            cg = t * 0.8f * 0.33333334f;
            cr = t * 0.33333334f;
            cb = t * 0.5f * 0.33333334f;
        } else {
            f32 t = (f32)n;
            cg = t * 0.8f * 0.0833333358f;
            cr = t * 0.0833333358f;
            cb = t * 0.5f * 0.0833333358f;
        }
        if (D_001A4BE0_0036E578.h2874 != 0) {
            func_003886E8(&off, self + 0xD0, -1.0f);
            func_003BDA38(self, 0, &pos);
        } else {
            off = D_001A4BE0_0036E578.aim;
            func_003BDA38(self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &off);
        func_003886E8(&off2, D_001A4BE0_0036E578.moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &off2);
        if (v->light == -1) {
            v->light = func_L01_00421F08(&pos, 8.0f, 0.0f, cr, cg, cb);
        } else {
            Light_0036E578 *l = &D_L01_001F1BC0[v->light];
            l->pos = pos;
            l->pos.w = 8.0f;
            l->r = cr;
            l->g = cg;
            l->b = cb;
        }
        func_003883C8(&v->flash);
    } else if (v->light != -1) {
        func_L01_00421FE0(v->light);
        v->light = -1;
        v->flash = 0;
    }
    if (self[0x43] == 2) {
        if (v->light != -1)
            func_L01_00421FE0(v->light);
        v->light = -1;
        v->flash = 0;
    }
}
/* localdecomp:end func_L01_0036D5A0 */
