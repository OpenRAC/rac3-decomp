#include "common.h"
#include "vu0.h"

typedef int q_0039BA28 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0039BA28;

/* localdecomp:start func_L28_0039B910 */
extern u8 D_001426E0[];
extern s16 D_001A4DC0[];
extern s32 D_L28_001DE840;
extern s32 D_001A82AC[];
extern s32 D_001D545C_0039B910;
__asm__(".extern D_001D545C_0039B910, 16");
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0041A5B0(s32, s32);
/* Once, while the byte +0x73 of D_001426E0 is clear, moves the hero to a fixed position in this
   level and sets the moby to state 1. In state 1, after the level's frame counter passes 15000,
   asks for help message 0xC9E unless this level's bit in D_001A82AC is set. */
void func_L28_0039B910(u8 *moby) {
    u8 *level_flags = D_001426E0;
    f32 position[4];
    f32 angles[4];
    s32 level_bit, shown_bits;
    if (level_flags[0x73] == 0) {
        if (moby[0x20] == 0) {
            moby[0x30] = 0xFF;
            position[0] = 474.54998779f;
            position[1] = 445.32998657f;
            position[2] = 972.21997070f;
            /* Only the third angle is set; the other two are left as they were on the stack. */
            angles[2] = -3.11999988f;
            func_L01_004F50C8(position, angles, 0, 1);
            level_flags[0x73] = 1;
            D_001A4DC0[0] = 200;
            func_L01_004450F0(moby, 1, -1);
        }
    }
    if (moby[0x20] == 1) {
        if (D_L28_001DE840 > 0x3A98) {
            shown_bits = D_001A82AC[0];
            level_bit = 1 << D_001D545C_0039B910;
            if ((shown_bits & level_bit) == 0) {
                func_L01_0041A5B0(0xC9E, 0x61);
            }
        }
    }
}
/* localdecomp:end func_L28_0039B910 */

/* localdecomp:start func_L28_0039BA28 */
extern f32 D_L28_001DDDC0;
__asm__(".extern D_L28_001DDDC0, 4");
extern f32 D_L28_001DDDC4;
__asm__(".extern D_L28_001DDDC4, 4");
extern f32 D_L28_001DDDC8;
__asm__(".extern D_L28_001DDDC8, 4");
extern f32 D_L28_001DDDCC;
__asm__(".extern D_L28_001DDDCC, 4");
extern f32 D_L28_001DDDD0;
__asm__(".extern D_L28_001DDDD0, 4");
extern f32 D_L28_001DDDD4;
__asm__(".extern D_L28_001DDDD4, 4");
extern s32 D_L28_001DDDD8;
__asm__(".extern D_L28_001DDDD8, 4");
extern f32 D_L28_001DDDDC;
__asm__(".extern D_L28_001DDDDC, 4");
extern f32 D_L28_001DDDE0;
__asm__(".extern D_L28_001DDDE0, 4");
extern f32 D_L28_001DDDE4;
__asm__(".extern D_L28_001DDDE4, 4");
extern f32 D_L28_001DDDE8;
__asm__(".extern D_L28_001DDDE8, 4");
extern f32 D_L28_001DDDEC;
__asm__(".extern D_L28_001DDDEC, 4");
extern s32 D_L28_001DDDF4;
__asm__(".extern D_L28_001DDDF4, 4");
extern s32 D_L28_001DDDF8;
__asm__(".extern D_L28_001DDDF8, 4");
extern s32 D_L28_001DDDFC;
__asm__(".extern D_L28_001DDDFC, 4");
extern s32 D_L28_001DDE00;
__asm__(".extern D_L28_001DDE00, 4");
extern f32 D_L28_001DDE04;
__asm__(".extern D_L28_001DDE04, 4");
extern f32 D_L28_001DDE08;
__asm__(".extern D_L28_001DDE08, 4");
extern f32 D_L28_001DDE0C;
__asm__(".extern D_L28_001DDE0C, 4");
extern f32 D_L28_001DDE10;
__asm__(".extern D_L28_001DDE10, 4");
extern f32 D_L28_001DDE14;
__asm__(".extern D_L28_001DDE14, 4");
extern f32 D_L28_001DDE18;
__asm__(".extern D_L28_001DDE18, 4");
extern f32 D_L28_001DDE1C;
__asm__(".extern D_L28_001DDE1C, 4");
extern f32 D_L28_001DDE20;
__asm__(".extern D_L28_001DDE20, 4");
extern f32 D_L28_001DDE24;
__asm__(".extern D_L28_001DDE24, 4");
extern f32 D_L28_001DDE28;
__asm__(".extern D_L28_001DDE28, 4");
extern s32 D_L28_001DDE2C;
__asm__(".extern D_L28_001DDE2C, 4");
extern s32 D_L28_001DDE30;
__asm__(".extern D_L28_001DDE30, 4");
extern s32 D_L28_001DDE34;
__asm__(".extern D_L28_001DDE34, 4");
extern s32 D_L28_001DDE38;
__asm__(".extern D_L28_001DDE38, 4");
extern s32 D_L28_001DDE3C;
__asm__(".extern D_L28_001DDE3C, 4");
extern s32 D_L28_001DDE40;
__asm__(".extern D_L28_001DDE40, 4");
extern s32 D_L28_001DDE44;
__asm__(".extern D_L28_001DDE44, 4");
extern s32 D_L28_001DDE48;
__asm__(".extern D_L28_001DDE48, 4");
extern s32 D_L28_001DDE4C;
__asm__(".extern D_L28_001DDE4C, 4");
extern s32 D_L28_001DDE50;
__asm__(".extern D_L28_001DDE50, 4");
extern f32 D_L28_001DDE54;
__asm__(".extern D_L28_001DDE54, 4");
extern f32 D_L28_001DDE58;
__asm__(".extern D_L28_001DDE58, 4");
extern f32 D_L28_001DDE5C;
__asm__(".extern D_L28_001DDE5C, 4");
extern f32 D_L28_001DDE60;
__asm__(".extern D_L28_001DDE60, 4");
extern f32 D_L28_001DDE64;
__asm__(".extern D_L28_001DDE64, 4");
extern f32 D_L28_001DDE68;
__asm__(".extern D_L28_001DDE68, 4");
extern f32 D_L28_001DDE6C;
__asm__(".extern D_L28_001DDE6C, 4");
extern f32 D_L28_001DDE70;
__asm__(".extern D_L28_001DDE70, 4");
extern f32 D_L28_001DDE74;
__asm__(".extern D_L28_001DDE74, 4");
extern f32 D_L28_001DDE78;
__asm__(".extern D_L28_001DDE78, 4");
extern s32 D_L28_001DDE7C;
__asm__(".extern D_L28_001DDE7C, 4");
extern s32 D_L28_001DDE80;
__asm__(".extern D_L28_001DDE80, 4");
extern s32 D_L28_001DDE84;
__asm__(".extern D_L28_001DDE84, 4");
extern s32 D_L28_001DDE88;
__asm__(".extern D_L28_001DDE88, 4");
extern s32 D_L28_001DDE8C;
__asm__(".extern D_L28_001DDE8C, 4");
extern s32 D_L28_001DDE90;
__asm__(".extern D_L28_001DDE90, 4");
extern s32 D_L28_001DDE94;
__asm__(".extern D_L28_001DDE94, 4");
extern s32 D_L28_001DDE98;
__asm__(".extern D_L28_001DDE98, 4");
extern f32 D_L28_001DDE9C;
__asm__(".extern D_L28_001DDE9C, 4");
extern s32 D_L28_001DDEA0;
__asm__(".extern D_L28_001DDEA0, 4");
extern s32 D_L28_001DDEA4;
__asm__(".extern D_L28_001DDEA4, 4");
extern f32 D_L28_001DDEA8;
__asm__(".extern D_L28_001DDEA8, 4");
extern f32 D_L28_001DDEAC;
__asm__(".extern D_L28_001DDEAC, 4");
extern f32 D_L28_001DDEB0;
__asm__(".extern D_L28_001DDEB0, 4");
extern f32 D_L28_001DDEB4;
__asm__(".extern D_L28_001DDEB4, 4");
extern f32 D_L28_001DDEB8;
__asm__(".extern D_L28_001DDEB8, 4");
extern f32 D_L28_001DDEBC;
__asm__(".extern D_L28_001DDEBC, 4");


extern u8 *D_L28_001DEC9C;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 D_L28_001DE840;
extern s32 D_L28_001E8298[];
extern u8 *D_001A73E8[];
extern u8 D_001A4BE0[];

extern s32 func_L28_0039CCD8(u8 *);
extern void func_L08_003A0D40(void *);
extern void func_L28_0039D280(u8 *);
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
static inline f32 fmin_0039BA28(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
/* Returns the smaller of two floats. */
static inline f32 fmin2_0039BA28(f32 a, f32 b) {
    return a < b ? a : b;
}
#define FRAMES(x) (((x) * 5 + 2) / 6)
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

/* Update of the small amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. This size bursts without splitting. */
void func_L28_0039BA28(u8 *self) {
    V4_0039BA28 v;
    V4_0039BA28 a;
    V4_0039BA28 b;
    V4_0039BA28 c;
    V4_0039BA28 n;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *linked;
    s32 linked_index;
    s32 i, j, k, step, n8;
    f32 heading, lifetime, facing_dot, splash_size, saved_a4;

    if (func_L28_0039CCD8(self) != 0) {
        func_L08_003A0D40(self);
        func_003C2880(self);
        return;
    }

    /* a, b and c are scratch vectors; in the particle loops a is the position and b and c the
       start and end velocities. */
    switch (self[0x20]) {
    case 1:
        if (S32(pvars, 0x1BC) == 2) {
            func_L01_004450F0(self, 2, -1);
            break;
        }
        linked_index = S32(pvars, 0x1B0);
        if (linked_index != -1) {
            linked = D_L28_001DEC9C + (linked_index << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                if (func_00382468(0x32) == 0) {
                    func_L01_004450F0(self, 2, -1);
                    break;
                }
            }
        } else if (S32(pvars, 0x1B8) != linked_index) {
            linked = D_L28_001DEC9C + (S32(pvars, 0x1B8) << 8);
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
                *(q_0039BA28 *)(self + 0xC0) = *(q_0039BA28 *)&v;
            }
            func_0038CE90(self + 0xD0, self + 0xE0, self + 0xC0);
            func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
            func_0038CE90(self + 0xC0, self + 0xD0, self + 0xE0);
            func_0038CF68(self + 0xC0, self + 0xC0, 1.0f);
            F32(pvars, 0x1C8) = F32(self, 0x2C);
            func_003A52A0(6, 0, self);
        }
        func_L01_0045D218(self, self + 0x10);
        F32(self, 0x2C) = fmin2_0039BA28(F32(pvars, 0x1C8) * (f32)U16(self, 0x96) / 25.0f, F32(pvars, 0x1C8));
        if (self[0x60] & 2) {
            func_L01_004450F0(self, 3, -1);
            if (self[0x43] != 1) {
                func_003C3A10(self, 1, 0, 8);
            }
            F32(self, 0x2C) = F32(pvars, 0x1C8);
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
        if (S32(pvars, 0x1C0) != 0 && (func_00382468(0x19) == 0 || U16(self, 0x96) > 0x19)) {
            func_L01_004450F0(self, 5, -1);
            S32(pvars, 0x1C0) = 0;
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
            qzero(pvars + 0x1A0);
            F32(pvars, 0x1A0) = func_0038D098(wander_angle) * wander_radius;
            F32(pvars, 0x1A4) = func_0038D0B0(wander_angle) * wander_radius;
            vec_add_ab(pvars + 0x1A0, pvars + 0x1A0, pvars + 0x190);
            func_L01_0045BD78(self, D_L28_001DDDC4 * 0.5f * 0.00040000002f, D_L28_001DDDC0 * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        func_0038CF68(&a, self + 0xC0, 3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        func_L01_0045D218(self, &v);
        heading = func_0038D160(F32(pvars, 0x1A0) - F32(self, 0x10), F32(pvars, 0x1A4) - F32(self, 0x14));
        if (func_0038DBA0(F32(self, 0xF8), heading) > 0.17453292f) {
            func_0038D890(self + 0xC0, self + 0xC0, self + 0xE0, 0.09075713f);
            func_0038D890(self + 0xD0, self + 0xD0, self + 0xE0, 0.09075713f);
            F32(self, 0xF8) = func_0038D160(F32(self, 0xC0), F32(self, 0xC4));
        }
        if (func_0038CF38(self + 0x10, pvars + 0x1A0) < 0.75f) {
            func_L01_004450F0(self, 4, -1);
        }
        if (S16(pvars, 0x174) == 1 || FRAMES(D_L28_001DDDF4) < U16(self, 0x96)) {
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
        if (FRAMES(D_L28_001DDDF8) < U16(self, 0x96) && func_00382468(0x53) == 0) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x43] != 0) {
                func_003C3A10(self, 0, 0, 8);
            }
            self[0xBC] = 0;
            func_L01_0045BD78(self, D_L28_001DDDC4 * 0.00040000002f, D_L28_001DDDC0 * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (self[0xBC] == 0) {
            func_L01_0045D218(self, pvars + 0x160);
            F32(self, 0xF8) = func_0038D160(F32(self, 0xC0), F32(self, 0xC4));
            if (func_00382468(FRAMES(D_L28_001DDDFC)) == 0) {
                func_L01_004450F0(self, 7, -1);
            }
            vec_sub_ba(&v, pvars + 0x160, self + 0x10);
            func_0038CF68(&v, &v, 1.0f);
            facing_dot = func_0038CE68(&v, self + 0xC0);
            if (func_0038CF38(self + 0x10, pvars + 0x160) < D_L28_001DDDC8 && D_L28_001DDDCC < facing_dot) {
                self[0xBC] = 1;
                if (self[0x43] != 4) {
                    func_003C3A10(self, 4, 0, 8);
                }
                func_L01_0045BD78(self, D_L28_001DDDD4 * 0.00040000002f, D_L28_001DDDD0 * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (self[0xBC] == 1) {
            if (func_L01_004395E0(self) > 11.0f && func_L01_004395E0(self) < 18.0f && self[0x42] == 4 &&
                func_0038CF38(self + 0x10, pvars + 0x160) > 1.75f) {
                saved_a4 = F32(pvars, 0xA4);
                S32(pvars, 0xA4) = 0;
                for (step = 0; step < D_L28_001DDDD8; step++) {
                    vec_sub_ba(&v, pvars + 0x160, self + 0x10);
                    func_0038CE20(&v, &v, 1.0f / (f32)D_L28_001DDDD8);
                    vec_add_ba(&a, self + 0x10, &v);
                    func_L01_0045D218(self, &a);
                    S32(pvars, 0x12C) = D_L28_001DE840 - 1;
                }
                F32(pvars, 0xA4) = saved_a4;
                {
                    u8 *hero_data = D_001A4BE0;
                    func_L01_004468C8(self, 0, 1.1f, S32(pvars, 0x170) == S32(hero_data, 0x25C0) ? 1 : 0x10001, 3.0f, 1.5f, 0, 1, 0);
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
            func_003C3A10(self, 3, 7, 5);
        }
        func_L01_0045D218(self, self + 0x10);
        if (self[0x60] & 2) {
            func_L01_004450F0(self, self[0x94], -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(self) != 0) {
            if (self[0x43] != 3) {
                func_003C3A10(self, 3, 6, 2);
            }
            func_L01_0045BD78(self, D_L28_001DDDE4 * 0.00040000002f, D_L28_001DDDE0 * 0.020000001f, 0.010053097f,
                              0.25132743f);
            S32(pvars, 0xA8) |= 0x10;
            F32(self, 0x48) = D_L28_001DDDDC;
            v = *(V4_0039BA28 *)(self + 0xE0);
            for (n8 = 0; n8 < D_L28_001DDE00; n8++) {
                f32 angle, speed, rise, size_scale, lifetime;
                s32 start_color, end_color;
                angle = func_00382538();
                speed = func_003824E0(D_L28_001DDE10, D_L28_001DDE14);
                rise = func_003824E0(D_L28_001DDE18, D_L28_001DDE1C);
                qzero(&b);
                b.x += func_0038D098(angle) * (speed * 0.020000001f);
                b.y += func_0038D0B0(angle) * (speed * 0.020000001f);
                func_0038CF68(&n, &v, rise * 0.020000001f);
                vec_add_ba(&b, &b, &n);
                c = b;
                func_0038CF68(&n, &v, -(D_L28_001DDE20 * 0.00040000002f) * (f32)FRAMES(D_L28_001DDE40));
                vec_add_ab(&c, &c, &n);
                size_scale = func_003824E0(0.5f, 1.5f);
                b.w = size_scale * D_L28_001DDE24;
                c.w = size_scale * D_L28_001DDE28;
                func_0038CF68(&a, &v, D_L28_001DDE04);
                vec_add_ba(&a, &a, self + 0x10);
                func_003C4C18(&a, D_L28_001DDE08);
                func_003C4C18(&c, D_L28_001DDE0C * 0.020000001f);
                start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDE2C, D_L28_001DDE34);
                end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDE30, D_L28_001DDE38);
                lifetime = func_003824E0((f32)D_L28_001DDE44, (f32)D_L28_001DDE48);
                func_L01_00463378(&a, &b, &c, start_color, end_color, FRAMES(D_L28_001DDE3C), FRAMES(D_L28_001DDE40),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        func_0038CF68(&a, self + 0xC0, -3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        func_L01_0045D218(self, &v);
        func_0038CF68(&b, self + 0xE0, D_L28_001DDDEC);
        vec_add_ab(&b, &b, self + 0x10);
        if (func_L01_003FB640(&b, 0, self, D_L28_001DDDE8) != 0) {
            S32(pvars, 0xA8) &= ~0x10;
            func_L01_00446780(self, &b, 0x10000, 0, 1, 0, D_L28_001DDDE8, 5.0f, 1.0f);
            func_L01_004450F0(self, 9, -1);
        }
        if ((self[0x60] & 2) || func_00382468((s32)((60.0f / D_L28_001DDDDC * 5.0f + 2.0f) / 6.0f)) == 0) {
            S32(pvars, 0xA8) &= ~0x10;
            func_L01_004450F0(self, 9, -1);
        }
        break;
    case 9:
        func_L08_003A0D40(self);
        v = *(V4_0039BA28 *)(self + 0xE0);
        for (i = 0; i < D_L28_001DDE98; i++) {
            func_0038CF68(&a, &v, func_003824E0(D_L28_001DDEA8, D_L28_001DDEAC) * 0.020000001f);
            func_003C4C18(&a, D_L28_001DDEBC * 0.020000001f);
            func_0038CF68(&b, &v, D_L28_001DDE9C);
            vec_add_ab(&b, &b, self + 0x10);
            func_003C4C18(&b, D_L28_001DDEB8);
            splash_size = func_003824E0(D_L28_001DDEB0, D_L28_001DDEB4) * 210000.0f;
            func_L01_004739D8(&b, &a, D_L28_001DDEA0, D_L28_001DDEA4, FRAMES(func_00382498(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < D_L28_001DDE4C; j++) {
            f32 angle, speed, rise;
            a = *(V4_0039BA28 *)(self + 0x10);
            func_003C4C18(&a, D_L28_001DDE54);
            angle = func_00382538();
            speed = func_003824E0(D_L28_001DDE60, D_L28_001DDE64);
            rise = func_003824E0(D_L28_001DDE68, D_L28_001DDE6C);
            qzero(&b);
            b.x += func_0038D098(angle) * (speed * 0.020000001f);
            b.y += func_0038D0B0(angle) * (speed * 0.020000001f);
            b.z += rise * 0.020000001f;
            c = b;
            c.z -= D_L28_001DDE70 * 0.00040000002f * (f32)FRAMES(D_L28_001DDE90);
            for (k = 0; k < D_L28_001DDE50; k++) {
                f32 size_scale, lifetime;
                s32 start_color, end_color;
                size_scale = func_003824E0(0.5f, 1.5f);
                b.w = size_scale * D_L28_001DDE74;
                c.w = size_scale * D_L28_001DDE78;
                func_003C4C18(&a, D_L28_001DDE58);
                func_003C4C18(&c, D_L28_001DDE5C * 0.020000001f);
                start_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDE7C, D_L28_001DDE84);
                end_color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DDE80, D_L28_001DDE88);
                lifetime = (f32)D_L28_001DDE94;
                lifetime = func_003824E0(lifetime * 0.5f, lifetime * 2.5f);
                func_L01_00463378(&a, &b, &c, start_color, end_color, FRAMES(D_L28_001DDE8C), FRAMES(D_L28_001DDE90),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        func_003C2880(self);
        return;
    }
    func_L28_0039D280(self);
}
/* localdecomp:end func_L28_0039BA28 */

/* localdecomp:start func_L28_0039CCD8 */
typedef int q_0039CCD8 __attribute__((mode(TI)));
extern s32 func_L28_0039D038(void *);
extern void func_003C2880(void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 func_L01_0044CE88(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_L02_00351780(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L08_003A0D40(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the small amoeboid: any hit knocks it back facing against the
   push (state 8), or bursts it at once (state 9) if it hit itself. Then runs the infection
   update and roster and target upkeep. Returns 1 if the caller should stop: the moby was removed
   or died here, or pvars +0x3E is 2. */
s32 func_L28_0039CCD8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    s32 state;
    vu0_v4 knock_dir;
    if (moby[0x20] == 0) {
        if (func_L28_0039D038(moby) != 0) return 1;
    }
    if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0x198) - 200.0f) {
        func_003C2880(moby);
        return 1;
    }
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (func_0038CB00(pvars + 0x36) == 0) hit = 0;
    /* With no health left and no hit, the next line reads through a null pointer. */
    if (hit != 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        if (*(u8 **)(hit + 0x20) == moby) {
            func_L01_004450F0(moby, 9, -1);
        } else {
            pvars[0x47] = func_L01_0044CE88(*(u8 **)(hit + 0x20));
            func_0038CF68(&knock_dir, hit + 0x10, -1.0f);
            if (abs_asm(func_0038CE68(&knock_dir, moby + 0xE0) < 0.9f)) *(q_0039CCD8 *)(moby + 0xC0) = *(q_0039CCD8 *)&knock_dir;
            func_0038CE90(moby + 0xD0, moby + 0xE0, moby + 0xC0);
            func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
            func_0038CE90(moby + 0xC0, moby + 0xD0, moby + 0xE0);
            func_0038CF68(moby + 0xC0, moby + 0xC0, 1.0f);
            *(s16 *)(pvars + 0x36) = 0x21;
            func_L01_004450F0(moby, 8, -1);
        }
        func_L02_00351780(moby);
    }
    moby[0xA8] = 0xFF;
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        func_L08_003A0D40(moby);
        return 1;
    }
    if (pvars[0x3E] == 2) return 1;
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x184), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x188), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x18C), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039CCD8 */

/* localdecomp:start func_L28_0039D038 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

typedef int u128_0039D038 __attribute__((mode(TI)));
extern f32 D_L28_001DDDC0;
extern f32 D_L28_001DDDC4;
extern u8 D_L28_001DDDF0;
__asm__(".extern D_L28_001DDDC0, 4");
__asm__(".extern D_L28_001DDDC4, 4");
__asm__(".extern D_L28_001DDDF0, 1");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C7DD8(void *);
typedef struct { u8 pad[0x23]; u8 f23; u8 pad2[0x10]; u16 f34; u8 pad3[0x82]; s32 fB8; } S_0039D038;
/* Sets up a small amoeboid: saves its home position, movement and collision settings and 1
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 func_L28_0039D038(void *self) {
    u8 *moby = self;
    f32 walk_accel, walk_speed;
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(u128_0039D038 *)(pvars + 0x190) = *(u128_0039D038 *)(moby + 0x10);
    if (*(s16 *)(moby + 0xB2) == 0) {
        *(s32 *)(pvars + 0x1B0) = -1;
        *(s32 *)(pvars + 0x1B8) = -1;
    }
    moby[0x23] = 0x70;
    ((S_0039D038 *)moby)->f34 |= 0x2100;
    ((S_0039D038 *)moby)->fB8 = 0;
    walk_accel = D_L28_001DDDC4 * 0.00040000002f;
    walk_speed = D_L28_001DDDC0 * 0.020000001f;
    *(s32 *)(pvars + 0xA8) |= 5;
    *(f32 *)(pvars + 0x78) = 0.7f;
    *(f32 *)(pvars + 0x70) = 0.4f;
    *(f32 *)(pvars + 0x74) = 0.15000001f;
    *(f32 *)(pvars + 0x7C) = 0.7f;
    *(f32 *)(pvars + 0x80) = 12.566371f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, walk_accel, walk_speed, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 1;
        *(f32 *)(pvars + 0x30) = 1.0f;
    }
    *(f32 *)(pvars + 0x40) = 0.25f;
    pvars[0x39] = D_L28_001DDDF0;
    pvars[0x3F] = 1;
    pvars[0x64] = 1;
    pvars[0x3E] = 1;
    func_L01_004450F0(moby, 3, -1);
    if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 0);
    if (*(s32 *)(pvars + 0x1B0) != -1 || *(unsigned long *)(pvars + 0x1B8) != 0xFFFFFFFFUL) {
        func_L01_004450F0(moby, 1, -1);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    }
    func_003C7DD8(moby);
    return 0;
}
/* localdecomp:end func_L28_0039D038 */
