#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow D_L01_002C5640[];
extern u8 D_001425C0[];
extern s32 D_001A71A0 __attribute__((section(".data")));
extern void *D_L01_001DB02C;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;

extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(u8 *);
extern void func_L01_00444070(void *, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);

/* NTSC-U counterpart of func_L01_003D6398. */
/* localdecomp:start func_L01_003D48B8 */
typedef struct {
    vu0_v4 velocity;
    vu0_v4 spin;
    s16 timer;
    s16 cooldown;
    s32 big;
    s32 effect;
} Vars_003D6398;
typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 field50;
    s32 field54;
    s32 field58;
    f32 field5C;
} Move_003D6398;
typedef struct {
    vu0_v4 dir;
    u8 *owner;
    s32 flags;
    u8 kind, count;
    s16 oclass;
    f32 damage;
    s32 field20;
} Hit_003D6398;
typedef struct { s32 w[3]; } Options_003D6398;
extern Options_003D6398 D_L01_001DF468;
extern f32 D_L01_001DF440;
__asm__(".extern D_L01_001DF440, 4");
extern f32 D_L01_001DF44C;
__asm__(".extern D_L01_001DF44C, 4");
extern f32 D_L01_001DF450;
__asm__(".extern D_L01_001DF450, 4");
extern f32 D_L01_001DF460;
__asm__(".extern D_L01_001DF460, 4");
/* A weapon projectile's update (34 places): in flight it moves, spins and sweeps for collisions,
 * steers toward the nearest enemy when its weapon row's level is 2 or more, and explodes on a hit;
 * at that level it also trails particles every frame. */
void func_L01_003D48B8(u8 *self) {
    extern void func_003BFC18(void *, void *, s32);
    extern void func_L01_004C6EC8(void *, void *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_004C4190(void *, void *, f32);
    extern s32 func_L01_004C42C0(Move_003D6398 *, s32);
    extern s32 func_L01_004C73B0(s32);
    extern void func_00389118(void *, void *, void *);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_003BF5E0(void *);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00388730(void *, void *);
    extern void func_00388758(void *, void *, void *);
    extern f32 func_L01_00440918(f32, f32);
    extern void func_003BF2F8(void *, void *, f32);
    extern s32 func_003883C8(void *);
    extern void func_L01_00443840(void *, void *);
    extern void func_L01_004C4AB8(s32);
    extern void func_L01_004C41E8(void *, void *);
    extern s32 func_003CF790(void *, s32, void *, s32, f32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_004633E8(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern void *func_L01_0032FE90(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
    extern u8 *D_L01_001EEB00[];
    extern u8 *D_L01_00221118[];
    vu0_v4 dir;
    vu0_v4 pos;
    Vars_003D6398 *vars = *(Vars_003D6398 **)(self + 0x68);

    func_003BFC18(self + 0x10, &dir, 1);
    func_L01_004C6EC8(self + 0x10, self + 0x10);
    if (self[0x20] == 0) {
        {
            Options_003D6398 options;
            Move_003D6398 move;
            s32 hits, surface, collided;
            f32 radius;

            pos = *(vu0_v4 *)(self + 0x10);
            vec_add_ab(self + 0x10, self + 0x10, &vars->velocity);
            func_L01_004C4AD8(vars->effect, vars, 0);
            func_00388830(&vars->velocity, &vars->velocity, func_00388770(&vars->velocity) * 0.995f);
            func_L01_004C4190(self + 0x10, &vars->velocity, 0.004055556f);
            options = D_L01_001DF468;
            move.start = *(vu0_q *)&pos;
            move.end = *(vu0_q *)(self + 0x10);
            move.velocity = *(vu0_q *)&vars->velocity;
            move.options = options.w;
            move.mode = 3;
            move.radius = D_L01_001DF44C;
            move.factor0 = D_L01_001DF440;
            move.factor1 = 1.5f;
            move.field5C = 0.09f;
            move.hit = self;
            move.flags = 0;
            move.unknown = 0;
            move.field58 = 1;
            move.field50 = 1;
            hits = func_L01_004C42C0(&move, -1);
            surface = func_L01_004C73B0(move.field54);
            *(vu0_q *)(self + 0x10) = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            func_00389118(self + 0xC0, self + 0xC0, &vars->spin);
            func_00389118(self + 0xD0, self + 0xD0, &vars->spin);
            func_00389118(self + 0xE0, self + 0xE0, &vars->spin);
            if (hits > 0) {
                if ((D_L01_002C5640 + D_001425C0[0x8F])->level >= 2) {
                    s32 n = func_003CF790(self + 0x10, 1, (void *)D_001A71A0, 0, 7.0f);
                    s32 best = -1;
                    if (n != 0) {
                        f32 nearest = 10000.0f;
                        s32 i;
                        for (i = 0; i < n; i++) {
                            u8 *t = D_L01_001EEB00[i];
                            u8 *h;
                            if (t[0x31] != 0 && !func_003BF5E0(t) && (h = func_0037E0B8(t)) != 0 &&
                                !(*(f32 *)h <= 0.0f) && t != 0 && *(u8 **)(t + 0x24) != 0 &&
                                (*(u8 **)(t + 0x24))[0x46] == 5) {
                                f32 d = func_003887C8(t + 0x10, self + 0x10);
                                if (d < nearest) {
                                    nearest = d;
                                    best = i;
                                }
                            }
                        }
                        if (best >= 0) {
                            u8 *t = D_L01_001EEB00[best];
                            u8 *h = func_0037E0B8(t);
                            vu0_v4 axis, turn, side, to, part, aim;
                            f32 len;
                            axis = *(vu0_v4 *)(t + 0x10);
                            if (D_L01_001D673C) {
                                func_003886E8(&turn, t + 0xE0, *(f32 *)(h + 0x10));
                                vec_add_ab(&axis, &axis, &turn);
                            } else {
                                axis.z += *(f32 *)(h + 0x10);
                            }
                            func_003886E8(&turn, &dir, func_00388730(&dir, &vars->velocity));
                            vec_sub_ab(&side, &vars->velocity, &turn);
                            len = func_00388770(&side);
                            if (len != 0.0f) {
                                f32 dot;
                                vec_sub_ba(&to, &axis, self + 0x10);
                                dot = func_00388730(&to, &dir);
                                func_003886E8(&part, &dir, dot);
                                vec_sub_ab(&aim, &to, &part);
                                if (len < 0.06666667f) {
                                    len = 0.06666667f;
                                }
                                func_00388830(&aim, &aim, len);
                                vec_add_ab(&vars->velocity, &aim, &turn);
                            }
                        }
                    }
                }
                {
                vu0_v4 axis, turn;
                f32 angle, speed;
                axis = vars->velocity;
                axis.z = 0.0f;
                func_00388758(&axis, &axis, &dir);
                func_00388830(&axis, &axis, 1.0f);
                angle = func_L01_00440918(0.0f, 0.5235988f);
                if (fabs_asm(angle) < 1e-05f) {
                    func_003BF2F8(&turn, &dir, angle);
                    func_00389118(&axis, &axis, &turn);
                }
                speed = ((f32)vars->timer + 1.0f) * 0.017453292f * 0.016666668f;
                func_003BF2F8(&vars->spin, &axis, func_0037E250(speed, speed));
                func_0039FE80(0, 0, self);
                if (func_00388770(&vars->velocity) <= 0.008333334f) {
                    vars->timer = 0;
                }
                }
            }
            {
                Hit_003D6398 hit;
                hit.owner = self;
                hit.flags = 0x01030000;
                hit.field20 = 1;
                collided = 0;
                hit.damage = ((struct WeaponRow *)(D_L01_002C5640 + D_001425C0[0x8F]))->damage;
                hit.dir = vars->velocity;
                func_00388830(&hit.dir, &hit.dir, 1.0f);
                hit.kind = 3;
                hit.dir.w = 5627.925f;
                hit.count = 1;
                hit.oclass = *(s16 *)(self + 0xAA);
                radius = 2.0f;
                if (vars->big) {
                    radius = 8.0f;
                }
                if (func_003883C8(&vars->timer) || (hits > 0 && (u32)(surface - 1) < 2)) {
                    collided = 1;
                } else if (vars->cooldown == 0) {
                    s32 n = func_003CF790(self + 0x10, 1, (void *)D_001A71A0, 0, radius);
                    s32 i;
                    for (i = 0; i < n; i++) {
                        u8 *t = D_L01_001EEB00[i];
                        u8 *h = func_0037E0B8(t);
                        if (func_003BF5E0(t) || (h != 0 && 0.0f < *(f32 *)h && *(s16 *)(h + 6) == 0)) {
                            s16 c = *(s16 *)(t + 0xAA);
                            if (c != 0x189B && c != 0x1BC3) {
                                func_L01_00443840(t, &hit);
                                collided = 1;
                                break;
                            }
                        }
                    }
                } else {
                    if (--vars->cooldown < 0) {
                        vars->cooldown = 0;
                    }
                }
                if (collided) {
                    func_0039FE80(1, 0, self);
                    func_L01_0032FE90((vu0_q *)(self + 0x10), 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f,
                                      0, 0, 0, 0, 0, 0, 0x10000, (s32)D_L01_001DB02C, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    func_L01_004C4AB8(vars->effect);
                    func_003BD360(self);
                    return;
                }
            }
        }
    }
    {
        f32 scale = D_L01_001DF450;
        if (vars->big) {
            scale = D_L01_001DF460;
        }
        if (!D_L01_001D673C && !D_L01_001D6740) {
            func_L01_00444070(self, scale);
        }
    }
    if ((D_L01_002C5640 + D_001425C0[0x8F])->level >= 2) {
        vu0_v4 vel;
        u8 *p;
        s32 i;
        for (i = 0; i < 1; i++) {
            u32 color;
            u8 *q;
            pos = *(vu0_v4 *)(self + 0x10);
            pos.x += func_0037E250(-0.02f, 0.02f);
            pos.y += func_0037E250(-0.02f, 0.02f);
            pos.z += func_0037E250(-0.02f, 0.02f);
            func_L01_004C41E8(self + 0x10, &vel);
            func_003886E8(&vel, &vel, func_0037E250(0.4f, 1.0f) * 0.016666668f);
            if (func_0037E1D8(4)) {
                color = func_0037E208(0x40, 0x64) | 0x5F404000;
            } else {
                color = (func_0037E208(0x96, 0x64) << 16) | 0x5F002C2C;
            }
            q = func_L01_0046DCB8(&pos, &vel, func_0037E208(10, 15), color, 1, 0x4F, 0,
                                  58800.0f, 27299.998f, 0.0f, 0);
            if (q != 0) {
                q[2] = *D_L01_00221118[0x5B];
            }
        }
        func_L01_004C41E8(self + 0x10, &vel);
        func_003886E8(&vel, &vel, func_0037E250(0.4f, 1.0f) * 0.016666668f);
        pos.x += func_0037E250(-0.02f, 0.02f);
        pos.y += func_0037E250(-0.02f, 0.02f);
        pos.z += func_0037E250(-0.02f, 0.02f);
        {
            s32 count = func_0037E1D8(5) + 1;
            f32 size = func_0037E250(0.25f, 0.4f) * 210000.0f;
            p = func_L01_004633E8(&pos, count, &vel, func_0037E208(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
        }
        if (p != 0) {
            p[3] = func_0037E1D8(2) ? 0x44 : 0x48;
            *(s16 *)(p + 0xA) = 3;
        }
    }
}
/* localdecomp:end func_L01_003D48B8 */
