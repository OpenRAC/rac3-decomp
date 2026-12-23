#include "common.h"
#include "vu0.h"

typedef int q_0039D530 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0039D530;

/* localdecomp:start func_L28_0039D530 */
extern f32 D_L28_001DDF00;
__asm__(".extern D_L28_001DDF00, 4");
extern f32 D_L28_001DDF04;
__asm__(".extern D_L28_001DDF04, 4");
extern f32 D_L28_001DDF08;
__asm__(".extern D_L28_001DDF08, 4");
extern f32 D_L28_001DDF0C;
__asm__(".extern D_L28_001DDF0C, 4");
extern f32 D_L28_001DDF10;
__asm__(".extern D_L28_001DDF10, 4");
extern f32 D_L28_001DDF14;
__asm__(".extern D_L28_001DDF14, 4");
extern s32 D_L28_001DDF18;
__asm__(".extern D_L28_001DDF18, 4");
extern f32 D_L28_001DDF1C;
__asm__(".extern D_L28_001DDF1C, 4");
extern f32 D_L28_001DDF20;
__asm__(".extern D_L28_001DDF20, 4");
extern f32 D_L28_001DDF24;
__asm__(".extern D_L28_001DDF24, 4");
extern f32 D_L28_001DDF28;
__asm__(".extern D_L28_001DDF28, 4");
extern f32 D_L28_001DDF2C;
__asm__(".extern D_L28_001DDF2C, 4");
extern s32 D_L28_001DDF34;
__asm__(".extern D_L28_001DDF34, 4");
extern s32 D_L28_001DDF38;
__asm__(".extern D_L28_001DDF38, 4");
extern s32 D_L28_001DDF3C;
__asm__(".extern D_L28_001DDF3C, 4");
extern s32 D_L28_001DDF40;
__asm__(".extern D_L28_001DDF40, 4");
extern f32 D_L28_001DDF44;
__asm__(".extern D_L28_001DDF44, 4");
extern f32 D_L28_001DDF48;
__asm__(".extern D_L28_001DDF48, 4");
extern f32 D_L28_001DDF4C;
__asm__(".extern D_L28_001DDF4C, 4");
extern f32 D_L28_001DDF50;
__asm__(".extern D_L28_001DDF50, 4");
extern f32 D_L28_001DDF54;
__asm__(".extern D_L28_001DDF54, 4");
extern f32 D_L28_001DDF58;
__asm__(".extern D_L28_001DDF58, 4");
extern f32 D_L28_001DDF5C;
__asm__(".extern D_L28_001DDF5C, 4");
extern f32 D_L28_001DDF60;
__asm__(".extern D_L28_001DDF60, 4");
extern f32 D_L28_001DDF64;
__asm__(".extern D_L28_001DDF64, 4");
extern f32 D_L28_001DDF68;
__asm__(".extern D_L28_001DDF68, 4");
extern s32 D_L28_001DDF6C;
__asm__(".extern D_L28_001DDF6C, 4");
extern s32 D_L28_001DDF70;
__asm__(".extern D_L28_001DDF70, 4");
extern s32 D_L28_001DDF74;
__asm__(".extern D_L28_001DDF74, 4");
extern s32 D_L28_001DDF78;
__asm__(".extern D_L28_001DDF78, 4");
extern s32 D_L28_001DDF7C;
__asm__(".extern D_L28_001DDF7C, 4");
extern s32 D_L28_001DDF80;
__asm__(".extern D_L28_001DDF80, 4");
extern s32 D_L28_001DDF84;
__asm__(".extern D_L28_001DDF84, 4");
extern s32 D_L28_001DDF88;
__asm__(".extern D_L28_001DDF88, 4");
extern s32 D_L28_001DDF8C;
__asm__(".extern D_L28_001DDF8C, 4");
extern s32 D_L28_001DDF90;
__asm__(".extern D_L28_001DDF90, 4");
extern f32 D_L28_001DDF94;
__asm__(".extern D_L28_001DDF94, 4");
extern f32 D_L28_001DDF98;
__asm__(".extern D_L28_001DDF98, 4");
extern f32 D_L28_001DDF9C;
__asm__(".extern D_L28_001DDF9C, 4");
extern f32 D_L28_001DDFA0;
__asm__(".extern D_L28_001DDFA0, 4");
extern f32 D_L28_001DDFA4;
__asm__(".extern D_L28_001DDFA4, 4");
extern f32 D_L28_001DDFA8;
__asm__(".extern D_L28_001DDFA8, 4");
extern f32 D_L28_001DDFAC;
__asm__(".extern D_L28_001DDFAC, 4");
extern f32 D_L28_001DDFB0;
__asm__(".extern D_L28_001DDFB0, 4");
extern f32 D_L28_001DDFB4;
__asm__(".extern D_L28_001DDFB4, 4");
extern f32 D_L28_001DDFB8;
__asm__(".extern D_L28_001DDFB8, 4");
extern s32 D_L28_001DDFBC;
__asm__(".extern D_L28_001DDFBC, 4");
extern s32 D_L28_001DDFC0;
__asm__(".extern D_L28_001DDFC0, 4");
extern s32 D_L28_001DDFC4;
__asm__(".extern D_L28_001DDFC4, 4");
extern s32 D_L28_001DDFC8;
__asm__(".extern D_L28_001DDFC8, 4");
extern s32 D_L28_001DDFCC;
__asm__(".extern D_L28_001DDFCC, 4");
extern s32 D_L28_001DDFD0;
__asm__(".extern D_L28_001DDFD0, 4");
extern s32 D_L28_001DDFD4;
__asm__(".extern D_L28_001DDFD4, 4");
extern s32 D_L28_001DDFD8;
__asm__(".extern D_L28_001DDFD8, 4");
extern f32 D_L28_001DDFDC;
__asm__(".extern D_L28_001DDFDC, 4");
extern s32 D_L28_001DDFE0;
__asm__(".extern D_L28_001DDFE0, 4");
extern s32 D_L28_001DDFE4;
__asm__(".extern D_L28_001DDFE4, 4");
extern f32 D_L28_001DDFE8;
__asm__(".extern D_L28_001DDFE8, 4");
extern f32 D_L28_001DDFEC;
__asm__(".extern D_L28_001DDFEC, 4");
extern f32 D_L28_001DDFF0;
__asm__(".extern D_L28_001DDFF0, 4");
extern f32 D_L28_001DDFF4;
__asm__(".extern D_L28_001DDFF4, 4");
extern f32 D_L28_001DDFF8;
__asm__(".extern D_L28_001DDFF8, 4");
extern f32 D_L28_001DDFFC;
__asm__(".extern D_L28_001DDFFC, 4");


extern u8 *D_L28_001DEC9C;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 D_L28_001DE840;
extern s32 D_L28_001E8298[];
extern u8 *D_001A73E8[];
extern u8 D_001A4BE0[];

extern s32 func_L28_0039E820(u8 *);
extern void func_L28_0039EDB8(u8 *);
extern void func_L28_0039F010(u8 *);
extern void func_003C2880(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_0045D218(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern f32 func_L01_004395E0(void *);
extern void func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00446780(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_0038DBD8(f32, u32, u32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Returns the smaller of two floats. */
static inline f32 fmin_0039D530(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
/* Returns the smaller of two floats. */
static inline f32 fmin2_0039D530(f32 a, f32 b) {
    return a < b ? a : b;
}
#define FRAMES(x) (((x) * 5 + 2) / 6)
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

/* Update of the medium amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. On bursting it splits into two small ones. */
void func_L28_0039D530(u8 *self) {
    V4_0039D530 v;
    V4_0039D530 a;
    V4_0039D530 b;
    V4_0039D530 c;
    V4_0039D530 n;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *linked;
    s32 linked_index;
    s32 i, j, k, step, n8;
    f32 heading, lifetime, facing_dot, splash_size, saved_a4;

    if (func_L28_0039E820(self) != 0) {
        func_L28_0039EDB8(self);
        func_003C2880(self);
        return;
    }

    /* a, b and c are scratch vectors; in the particle loops a is the position and b and c the
       start and end velocities. */
    switch (self[0x20]) {
    case 1:
        if (S32(pvars, 0x1CC) == 2) {
            func_L01_004450F0(self, 2, -1);
            break;
        }
        linked_index = S32(pvars, 0x1C0);
        if (linked_index != -1) {
            linked = D_L28_001DEC9C + (linked_index << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                if (func_00382468(0x32) == 0) {
                    func_L01_004450F0(self, 2, -1);
                    break;
                }
            }
        } else if (S32(pvars, 0x1C8) != linked_index) {
            linked = D_L28_001DEC9C + (S32(pvars, 0x1C8) << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                if (func_00382468(0x32) == 0) {
                    func_L01_004450F0(self, 2, -1);
                    break;
                }
            }
        } else if (S16(pvars, 0x174) == 1) {
            if (func_00382468(0x32) == 0) {
                func_L01_004450F0(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            u8 *class_data = *(u8 **)(self + 0x24);
            U16(self, 0x34) &= ~0x41;
            U16(self, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(self, 0x98) = S32(class_data, 0x10);
            if (self[0x43] != 2) {
                func_003C3A10(self, 2, 0, 8);
            }
            S16(pvars, 0x36) = 0x21;
            F32(self, 0xC0) = 1.0f;
            S32(self, 0xC4) = 0;
            S32(self, 0xC8) = 0;
            vec_sub_ba(&v, pvars + 0x160, self + 0x10);
            func_0038CF68(&v, &v, 1.0f);
            if (abs_asm(func_0038CE68(&v, self + 0xE0) < 0.9f)) {
                *(q_0039D530 *)(self + 0xC0) = *(q_0039D530 *)&v;
            }
            func_0038CE90(self + 0xD0, self + 0xE0, self + 0xC0);
            func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
            func_0038CE90(self + 0xC0, self + 0xD0, self + 0xE0);
            func_0038CF68(self + 0xC0, self + 0xC0, 1.0f);
            F32(pvars, 0x1D8) = F32(self, 0x2C);
            func_003A52A0(6, 0, self);
        }
        func_L01_0045D218(self, self + 0x10);
        F32(self, 0x2C) = fmin2_0039D530(F32(pvars, 0x1D8) * (f32)U16(self, 0x96) / 25.0f, F32(pvars, 0x1D8));
        if (self[0x60] & 2) {
            func_L01_004450F0(self, 3, -1);
            if (self[0x43] != 1) {
                func_003C3A10(self, 1, 0, 8);
            }
            F32(self, 0x2C) = F32(pvars, 0x1D8);
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                func_003C3A10(self, 1, 0, 8);
            }
        }
        func_L01_0045D218(self, self + 0x10);
        if (S16(pvars, 0x174) == 1 && (func_00382468(0x32) == 0 || U16(self, 0x96) > 0x32)) {
            func_L01_004450F0(self, 6, -1);
            break;
        }
        if (S32(pvars, 0x1D0) != 0 && (func_00382468(0x19) == 0 || U16(self, 0x96) > 0x19)) {
            func_L01_004450F0(self, 5, -1);
            S32(pvars, 0x1D0) = 0;
        }
        break;
    case 4:
        if (func_L01_004561B8(self) != 0) {
            f32 wander_angle, wander_radius;
            if (self[0x42] != 0 && self[0x43] != 0) {
                func_003C3A10(self, 0, 0, 8);
            }
            wander_angle = func_00382538();
            wander_radius = func_003824E0(4.0f, 8.0f);
            qzero(pvars + 0x1B0);
            F32(pvars, 0x1B0) = func_0038D098(wander_angle) * wander_radius;
            F32(pvars, 0x1B4) = func_0038D0B0(wander_angle) * wander_radius;
            vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
            func_L01_0045BD78(self, D_L28_001DDF04 * 0.5f * 0.00040000002f, D_L28_001DDF00 * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        func_0038CF68(&a, self + 0xC0, 3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        func_L01_0045D218(self, &v);
        heading = func_0038D160(F32(pvars, 0x1B0) - F32(self, 0x10), F32(pvars, 0x1B4) - F32(self, 0x14));
        if (func_0038DBA0(F32(self, 0xF8), heading) > 0.17453292f) {
            func_0038D890(self + 0xC0, self + 0xC0, self + 0xE0, 0.09075713f);
            func_0038D890(self + 0xD0, self + 0xD0, self + 0xE0, 0.09075713f);
            F32(self, 0xF8) = func_0038D160(F32(self, 0xC0), F32(self, 0xC4));
        }
        if (func_0038CF38(self + 0x10, pvars + 0x1B0) < 0.75f) {
            func_L01_004450F0(self, 4, -1);
        }
        if (S16(pvars, 0x174) == 1 || FRAMES(D_L28_001DDF34) < U16(self, 0x96)) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                func_003C3A10(self, 1, 0, 8);
            }
        }
        func_L01_0045D218(self, self + 0x10);
        if (S16(pvars, 0x174) == 1) {
            func_L01_004450F0(self, 6, -1);
            break;
        }
        if (FRAMES(D_L28_001DDF38) < U16(self, 0x96) && func_00382468(0x53) == 0) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x43] != 0) {
                func_003C3A10(self, 0, 0, 8);
            }
            self[0xBC] = 0;
            func_L01_0045BD78(self, D_L28_001DDF04 * 0.00040000002f, D_L28_001DDF00 * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (self[0xBC] == 0) {
            func_L01_0045D218(self, pvars + 0x160);
            F32(self, 0xF8) = func_0038D160(F32(self, 0xC0), F32(self, 0xC4));
            if (func_00382468(FRAMES(D_L28_001DDF3C)) == 0) {
                func_L01_004450F0(self, 7, -1);
            }
            vec_sub_ba(&v, pvars + 0x160, self + 0x10);
            func_0038CF68(&v, &v, 1.0f);
            facing_dot = func_0038CE68(&v, self + 0xC0);
            if (func_0038CF38(self + 0x10, pvars + 0x160) < D_L28_001DDF08 && D_L28_001DDF0C < facing_dot) {
                self[0xBC] = 1;
                if (self[0x43] != 4) {
                    func_003C3A10(self, 4, 0, 8);
                }
                func_L01_0045BD78(self, D_L28_001DDF14 * 0.00040000002f, D_L28_001DDF10 * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (self[0xBC] == 1) {
            if (func_L01_004395E0(self) > 11.0f && func_L01_004395E0(self) < 18.0f && self[0x42] == 4 &&
                func_0038CF38(self + 0x10, pvars + 0x160) > 1.75f) {
                saved_a4 = F32(pvars, 0xA4);
                S32(pvars, 0xA4) = 0;
                for (step = 0; step < D_L28_001DDF18; step++) {
                    vec_sub_ba(&v, pvars + 0x160, self + 0x10);
                    func_0038CE20(&v, &v, 1.0f / (f32)D_L28_001DDF18);
                    vec_add_ba(&a, self + 0x10, &v);
                    func_L01_0045D218(self, &a);
                    S32(pvars, 0x12C) = D_L28_001DE840 - 1;
                }
                F32(pvars, 0xA4) = saved_a4;
                {
                    u8 *hero_data = D_001A4BE0;
                    func_L01_004468C8(self, 0, 1.1f, S32(pvars, 0x170) == S32(hero_data, 0x25C0) ? 1 : 0x10001, 7.0f, 1.5f, 0, 1, 0);
                }
            }
            if (self[0x60] & 2) {
                if (D_001A73E8[0] == self) {
                    func_L01_004450F0(self, 7, -1);
                } else {
                    func_L01_004450F0(self, 6, -1);
                }
            }
        }
        if (S16(pvars, 0x174) != 1) {
            func_L01_004450F0(self, 4, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(self) != 0 && self[0x43] != 3) {
            func_003C3A10(self, 3, 0, 5);
        }
        func_L01_0045D218(self, self + 0x10);
        if (self[0x60] & 2) {
            func_L01_004450F0(self, self[0x94], -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x43] != 3) {
                func_003C3A10(self, 3, 0, 2);
            }
            func_L01_0045BD78(self, D_L28_001DDF24 * 0.00040000002f, D_L28_001DDF20 * 0.020000001f, 0.010053097f,
                              0.25132743f);
            S32(pvars, 0xA8) |= 0x10;
            F32(self, 0x48) = D_L28_001DDF1C;
            v = *(V4_0039D530 *)(self + 0xE0);
            for (n8 = 0; n8 < D_L28_001DDF40; n8++) {
                f32 angle, speed, rise, size_scale, lifetime;
                s32 start_color, end_color;
                angle = func_00382538();
                speed = func_003824E0(D_L28_001DDF50, D_L28_001DDF54);
                rise = func_003824E0(D_L28_001DDF58, D_L28_001DDF5C);
                qzero(&b);
                b.x += func_0038D098(angle) * (speed * 0.020000001f);
                b.y += func_0038D0B0(angle) * (speed * 0.020000001f);
                func_0038CF68(&n, &v, rise * 0.020000001f);
                vec_add_ba(&b, &b, &n);
                c = b;
                func_0038CF68(&n, &v, -(D_L28_001DDF60 * 0.00040000002f) * (f32)FRAMES(D_L28_001DDF80));
                vec_add_ab(&c, &c, &n);
                size_scale = func_003824E0(0.5f, 1.5f);
                b.w = size_scale * D_L28_001DDF64;
                c.w = size_scale * D_L28_001DDF68;
                func_0038CF68(&a, &v, D_L28_001DDF44);
                vec_add_ba(&a, &a, self + 0x10);
                func_003C4C18(&a, D_L28_001DDF48);
                func_003C4C18(&c, D_L28_001DDF4C * 0.020000001f);
                start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDF6C, D_L28_001DDF74);
                end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDF70, D_L28_001DDF78);
                lifetime = func_003824E0((f32)D_L28_001DDF84, (f32)D_L28_001DDF88);
                func_L01_00463378(&a, &b, &c, start_color, end_color, FRAMES(D_L28_001DDF7C), FRAMES(D_L28_001DDF80),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        func_0038CF68(&a, self + 0xC0, -3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        func_L01_0045D218(self, &v);
        func_0038CF68(&b, self + 0xE0, D_L28_001DDF2C);
        vec_add_ab(&b, &b, self + 0x10);
        if (func_L01_003FB640(&b, 0, self, D_L28_001DDF28) != 0) {
            S32(pvars, 0xA8) &= ~0x10;
            func_L01_00446780(self, &b, 0x10000, 0, 1, 0, D_L28_001DDF28, 5.0f, 1.0f);
            if (F32(pvars, 0x30) < 0.0f) {
                func_L01_004450F0(self, 9, -1);
            } else if (D_L28_001E8298[0] == 0) {
                func_L01_004450F0(self, 6, -1);
            }
        }
        if ((self[0x60] & 2) ||
            (U16(self, 0x96) > 2 && func_00382468((s32)((60.0f / D_L28_001DDF1C * 5.0f + 2.0f) / 6.0f)) == 0)) {
            S32(pvars, 0xA8) &= ~0x10;
            if (F32(pvars, 0x30) < 0.0f) {
                func_L01_004450F0(self, 9, -1);
            } else {
                func_L01_004450F0(self, 6, -1);
            }
        }
        break;
    case 9:
        func_L28_0039EDB8(self);
        v = *(V4_0039D530 *)(self + 0xE0);
        for (i = 0; i < D_L28_001DDFD8; i++) {
            func_0038CF68(&a, &v, func_003824E0(D_L28_001DDFE8, D_L28_001DDFEC) * 0.020000001f);
            func_003C4C18(&a, D_L28_001DDFFC * 0.020000001f);
            func_0038CF68(&b, &v, D_L28_001DDFDC);
            vec_add_ab(&b, &b, self + 0x10);
            func_003C4C18(&b, D_L28_001DDFF8);
            splash_size = func_003824E0(D_L28_001DDFF0, D_L28_001DDFF4) * 210000.0f;
            func_L01_004739D8(&b, &a, D_L28_001DDFE0, D_L28_001DDFE4, FRAMES(func_00382498(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < D_L28_001DDF8C; j++) {
            f32 angle, speed, rise;
            a = *(V4_0039D530 *)(self + 0x10);
            func_003C4C18(&a, D_L28_001DDF94);
            angle = func_00382538();
            speed = func_003824E0(D_L28_001DDFA0, D_L28_001DDFA4);
            rise = func_003824E0(D_L28_001DDFA8, D_L28_001DDFAC);
            qzero(&b);
            b.x += func_0038D098(angle) * (speed * 0.020000001f);
            b.y += func_0038D0B0(angle) * (speed * 0.020000001f);
            b.z += rise * 0.020000001f;
            c = b;
            c.z -= D_L28_001DDFB0 * 0.00040000002f * (f32)FRAMES(D_L28_001DDFD0);
            for (k = 0; k < D_L28_001DDF90; k++) {
                f32 size_scale, lifetime;
                s32 start_color, end_color;
                size_scale = func_003824E0(0.5f, 1.5f);
                b.w = size_scale * D_L28_001DDFB4;
                c.w = size_scale * D_L28_001DDFB8;
                func_003C4C18(&a, D_L28_001DDF98);
                func_003C4C18(&c, D_L28_001DDF9C * 0.020000001f);
                start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDFBC, D_L28_001DDFC4);
                end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDFC0, D_L28_001DDFC8);
                lifetime = (f32)D_L28_001DDFD4;
                lifetime = func_003824E0(lifetime * 0.5f, lifetime * 2.5f);
                func_L01_00463378(&a, &b, &c, start_color, end_color, FRAMES(D_L28_001DDFCC), FRAMES(D_L28_001DDFD0),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        func_003C2880(self);
        return;
    }
    func_L28_0039F010(self);
}
/* localdecomp:end func_L28_0039D530 */

/* localdecomp:start func_L28_0039E820 */
typedef int q_0039E820 __attribute__((mode(TI)));
extern s32 func_L28_0039EBC8(void *);
extern void func_003C2880(void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 func_L01_0044CE88(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_L02_003A5138(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L28_0039EDB8(u8 *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_003C4A40(void *, void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the medium amoeboid: a hit takes its damage from the health at
   pvars +0x30, flashes the moby and knocks it back (state 8); a hit on itself, or running out of
   health, bursts it (state 9). Returns 1 if the caller should stop: the moby was removed or
   split here, or pvars +0x3E is 2. */
s32 func_L28_0039E820(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *attack;
    s32 state;
    vu0_v4 knock_dir;
    if (moby[0x20] == 0) {
        if (func_L28_0039EBC8(moby) != 0) return 1;
    }
    if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0x1A8) - 200.0f) {
        func_003C2880(moby);
        return 1;
    }
    func_L01_0044ABD0(moby, pvars + 0x180);
    attack = func_L01_00447490(moby, 0x10000, 0);
    if (func_0038CB00(pvars + 0x36) == 0) attack = 0;
    if (attack != 0) {
        *(f32 *)(pvars + 0x30) -= *(f32 *)(attack + 0x2C);
        if (*(u8 **)(attack + 0x20) != moby) goto chase;
    } else {
        if (!(*(f32 *)(pvars + 0x30) <= 0.0f)) goto done;
        if (moby[0x20] == 8) goto done;
        if (moby[0x20] == 9) goto done;
    }
    func_L01_004450F0(moby, 9, -1);
    goto hit;
chase:
            pvars[0x47] = func_L01_0044CE88(*(u8 **)(attack + 0x20));
            func_0038CF68(&knock_dir, attack + 0x10, -1.0f);
            if (abs_asm(func_0038CE68(&knock_dir, moby + 0xE0) < 0.9f)) *(q_0039E820 *)(moby + 0xC0) = *(q_0039E820 *)&knock_dir;
            func_0038CE90(moby + 0xD0, moby + 0xE0, moby + 0xC0);
            func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
            func_0038CE90(moby + 0xC0, moby + 0xD0, moby + 0xE0);
            func_0038CF68(moby + 0xC0, moby + 0xC0, 1.0f);
            *(s16 *)(pvars + 0x36) = 0x11;
            func_003C4A40(moby, pvars + 0x180);
            func_L01_004450F0(moby, 8, -1);
hit:
    func_L02_003A5138(moby);
done:
    moby[0xA8] = 0xFF;
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        func_L28_0039EDB8(moby);
        return 1;
    }
    if (pvars[0x3E] == 2) return 1;
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x190), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x194), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x198), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x19C), 10.0f, 1.0f);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x190), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x194), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x198), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x19C), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039E820 */

/* localdecomp:start func_L28_0039EBC8 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

typedef int u128_0039EBC8 __attribute__((mode(TI)));
extern f32 D_L28_001DDF00;
extern f32 D_L28_001DDF04;
extern u8 D_L28_001DDF30;
__asm__(".extern D_L28_001DDF00, 4");
__asm__(".extern D_L28_001DDF04, 4");
__asm__(".extern D_L28_001DDF30, 1");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C7DD8(void *);
typedef struct { u8 pad[0x23]; u8 f23; u8 pad2[0x10]; u16 f34; u8 pad3[0x82]; s32 fB8; } S34_0039EBC8;
/* Sets up a medium amoeboid: saves its home position, movement and collision settings and 10
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 func_L28_0039EBC8(void *self) {
    u8 *moby = self;
    f32 walk_accel, walk_speed;
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(u128_0039EBC8 *)(pvars + 0x1A0) = *(u128_0039EBC8 *)(moby + 0x10);
    if (*(s16 *)(moby + 0xB2) == 0) {
        *(s32 *)(pvars + 0x1C0) = -1;
        *(s32 *)(pvars + 0x1C8) = -1;
    }
    moby[0x23] = 0x70;
    ((S34_0039EBC8 *)moby)->f34 |= 0x2100;
    ((S34_0039EBC8 *)moby)->fB8 = 0;
    walk_accel = D_L28_001DDF04 * 0.00040000002f;
    walk_speed = D_L28_001DDF00 * 0.020000001f;
    *(s32 *)(pvars + 0xA8) |= 5;
    *(f32 *)(pvars + 0x78) = 2.0f;
    *(f32 *)(pvars + 0x70) = 0.75f;
    *(f32 *)(pvars + 0x74) = 0.15000001f;
    *(f32 *)(pvars + 0x7C) = 2.0f;
    *(f32 *)(pvars + 0x80) = 12.566371f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, walk_accel, walk_speed, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 10;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    *(f32 *)(pvars + 0x40) = 0.25f;
    pvars[0x39] = D_L28_001DDF30;
    pvars[0x64] = 1;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    func_L01_004450F0(moby, 3, -1);
    if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 0);
    if (*(s32 *)(pvars + 0x1C0) != -1 || *(unsigned long *)(pvars + 0x1C8) != 0xFFFFFFFFUL) {
        func_L01_004450F0(moby, 1, -1);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    }
    func_003C7DD8(moby);
    return 0;
}
/* localdecomp:end func_L28_0039EBC8 */

/* localdecomp:start func_L28_0039EDB8 */
extern s32 func_003A52A0(s32, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_0044A7D0(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L28_0039D038(void *);
extern void func_L01_004443E8(u8 *, s32, s32);
typedef int q_0039EDB8 __attribute__((mode(TI)));
/* Spawns one small amoeboid from a splitting one, offset `side` units sideways and a little
   upward, with the parent's orientation and target settings, and initializes it. */
static __inline__ void spawn_0039EDB8(u8 *self, u8 *pvars, f32 side) {
    vu0_v4 side_offset, up_offset;
    u8 *piece;
    u8 *piece_pvars;
    piece = func_003C24B0(0x1B5D, 0x200);
    if (piece != 0) {
        func_L01_00456160(piece, self);
        *(u16 *)(piece + 0x34) |= 0x20;
        func_L01_0044A7D0(piece);
        piece_pvars = *(u8 **)(piece + 0x68);
        *(s32 *)(piece_pvars + 0x180) = *(s32 *)(pvars + 0x190);
        *(s32 *)(piece_pvars + 0x188) = *(s32 *)(pvars + 0x198);
        *(f32 *)(piece_pvars + 0x18C) = *(f32 *)(pvars + 0x19C);
        *(f32 *)(piece_pvars + 0x184) = *(f32 *)(pvars + 0x194);
        *(u8 **)(piece_pvars + 0x1C) = piece_pvars + 0x70;
        *(u8 **)(piece_pvars + 0xC) = piece_pvars + 0x160;
        *(u8 **)(piece_pvars + 0x0) = piece_pvars + 0x30;
        *(s16 *)(piece_pvars + 0x36) = 0x1E;
        *(s32 *)(piece_pvars + 0x1BC) = 2;
        func_0038CF68(&side_offset, self + 0xD0, side);
        vec_add_ab(piece + 0x10, &side_offset, self + 0x10);
        func_0038CF68(&up_offset, self + 0xE0, 0.6f);
        vec_add_ab(piece + 0x10, &up_offset, piece + 0x10);
        *(q_0039EDB8 *)(piece + 0xC0) = *(q_0039EDB8 *)(self + 0xC0);
        *(q_0039EDB8 *)(piece + 0xD0) = *(q_0039EDB8 *)(self + 0xD0);
        *(q_0039EDB8 *)(piece + 0xE0) = *(q_0039EDB8 *)(self + 0xE0);
        *(s16 *)(piece + 0xB6) = 0x14;
        func_L28_0039D038(piece);
    }
}
/* Death of a medium amoeboid: plays two sounds, spawns two small ones to its left and right,
   records the kill and clears flag 0x20. */
void func_L28_0039EDB8(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    func_003A52A0(0, 0, self);
    func_003A52A0(1, 0, self);
    spawn_0039EDB8(self, pvars, 0.5f);
    spawn_0039EDB8(self, pvars, -0.5f);
    func_L01_004443E8(self, 0, 3);
    *(u16 *)(self + 0x34) &= 0xFFDF;
}
/* localdecomp:end func_L28_0039EDB8 */

/* localdecomp:start func_L28_0039F010 */
extern u8 D_L28_001E1540[];
extern void func_L01_00404808(void *, void *);
extern void func_L08_0039F4E8(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, u32);
/* Per-frame upkeep of the medium amoeboid: counts frames in the state (+0x96), probes the ground
   when visible and within 32 units of the point at D_L28_001E1540 (probably the camera), queues
   its extra draw callback unless dormant, and pulses its color. */
void func_L28_0039F010(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pulse_phase;
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L28_001E1540, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x20] != 1 && moby[0x31] != 0) func_L01_00404808(func_L08_0039F4E8, moby);
    pulse_phase = func_0038DAB8(*(f32 *)(pvars + 0x1DC), 0.15358898f);
    *(f32 *)(pvars + 0x1DC) = pulse_phase;
    *(s32 *)(moby + 0x78) = func_0038DBD8((func_0038D0B0(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039F010 */
