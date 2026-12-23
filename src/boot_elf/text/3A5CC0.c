#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3A57E8.c's earlier functions */
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
extern void func_003A5AF8(O_3A02D8 *obj);

/* localdecomp:start func_003A5CC0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A5CC0;
typedef struct { V4_003A5CC0 r[4]; } M_003A5CC0;
typedef struct { u8 pad[0x10]; s32 f10; } K_003A5CC0;
typedef struct {
    V4_003A5CC0 f00;
    V4_003A5CC0 pos;
    u8 pad20[4];
    K_003A5CC0 *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    u8 fBC;
    u8 padBD[0xC0 - 0xBD];
    V4_003A5CC0 m[4];
} O_003A5CC0;
typedef struct {
    u8 pad[0x80];
    V4_003A5CC0 f80;
    u8 pad90[0xB0 - 0x90];
    V4_003A5CC0 fB0;
    u8 padC0[0xE0 - 0xC0];
    V4_003A5CC0 fE0;
    u8 padF0[0x35C - 0xF0];
    O_003A5CC0 *f35C;
    s32 f360;
    u8 pad364[0x25C0 - 0x364];
    s32 f25C0;
} C_003A5CC0;
typedef struct { u8 pad[8]; f32 f8; } P_003A5CC0;
extern C_003A5CC0 D_001A4BE0;
extern O_003A5CC0 *D_0022D8B0_003A5CC0[20];
extern M_003A5CC0 D_0016C650;
extern P_003A5CC0 D_0022D900;
extern u128_t D_00227660[];
extern s32 D_001D5B94;
extern s32 D_001D5BEC;
extern s32 D_001D545C;
extern V4_003A5CC0 D_001D6F00 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F10 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F20 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F30 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F40 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F50 __attribute__((section(".sdata")));
extern f32 D_001D6F60[3] __attribute__((section(".sdata")));
extern f32 D_001D6F6C;
extern f32 D_001D6F70;
extern f32 D_001D6F74[3] __attribute__((section(".sdata")));
extern V4_003A5CC0 D_001D6F80 __attribute__((section(".sdata")));
__asm__(".extern D_001D6F00, 4");
__asm__(".extern D_001D6F10, 4");
__asm__(".extern D_001D6F20, 4");
__asm__(".extern D_001D6F30, 4");
__asm__(".extern D_001D6F40, 4");
__asm__(".extern D_001D6F50, 4");
__asm__(".extern D_001D6F60, 4");
__asm__(".extern D_001D6F6C, 4");
__asm__(".extern D_001D6F70, 4");
__asm__(".extern D_001D6F74, 4");
__asm__(".extern D_001D6F80, 4");
extern void func_0038D348(void *, void *, f32);
extern void func_0038D200(f32 *, void *, f32);
extern f32 func_0038D2E0(void *, void *);
extern void func_0038D950(void *, void *);
extern void func_0038D230(void *, void *, f32);
extern s32 func_0038E000(void *, f32);
extern f32 func_0038D318(void *, void *);
extern void func_0038D970(void *, void *);
extern void func_0038D3E0(void *, void *, void *);
extern void func_003C5608(void *);
extern void func_003C56D8(s32, s32, s32);
extern void func_003C4C60(f32 *, f32 *);
extern void func_003C3278(u8 *, s32, u8 *);
extern s32 func_003C4158_003A5CC0(void *, void *, s32, s32, f32);
extern f32 func_003C40E8_003A5CC0(void *, s32, s32, f32);
extern s32 func_003D4068_003A5CC0(void *, void *, s32, s32, s32);
extern f32 func_003C4558(f32 *, f32 *, f32, f32, f32, f32);
extern void func_003C6A38(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void func_003C6D48();
extern void func_003C8190(void *);
extern int func_003C5110_003A5CC0(unsigned char *);
extern void func_003C5160_003A5CC0(u8 *, void *, void *, void *);
/* Per-frame update of the player's ship moby and the part mobys attached to it (created on first
   use): orients and places the ship, eases a value in its animation data toward a rest height
   (higher while the hero is close by and a line probe from him hits something), then moves every
   part to follow joint 1 of the ship. A nonzero skip_aim stops level 11 from turning the ship
   toward its fixed point. */
void func_003A5CC0(O_003A5CC0 *ship, s32 skip_aim) {
    /* the stack slots the C++ original's block-scoped locals shared */
    union {
        M_003A5CC0 m;                               /* the camera matrix of the last part */
        struct { V4_003A5CC0 v, d, o, e; } s;       /* work vectors of the first two parts */
    } u;
    V4_003A5CC0 joint_pos;
    union {
        struct { V4_003A5CC0 at, dir; } aim;        /* turn towards the fixed point */
        struct { V4_003A5CC0 pos, rot, tmp; } ch;   /* one child: old position and angles */
    } w;
    V4_003A5CC0 *look_target;
    s32 has_ground;
    s32 hit;
    s32 i;
    s32 j;
    s32 k;
    f32 sign;
    f32 ground_z;

    if (D_0022D8B0_003A5CC0[0] == 0) {
        /* No parts exist yet, so this is the first frame: create them and pick the starting
           pose. */
        func_003A5AF8((O_3A02D8 *)ship);
        if (D_001D5B94 == 0) {
            has_ground = 1;
            if (D_001D5BEC != 0) {
                if (D_001D545C == 11) {
                    u.s.v.x = 526.922f;
                    u.s.v.y = 200.0f;
                    u.s.v.z = 819.262f;
                    for (i = 0; i < 25; i++) {
                        sign = 1.0f;
                        if (0.0f < D_001A4BE0.fB0.w) sign = -1.0f;
                        vec_sub_ab(&u.s.d, &u.s.v, &ship->pos);
                        func_0038D348(&u.s.d, &u.s.d, sign);
                        func_0038D200((f32 *)&u.s.d, &u.s.d, -1.0f);
                        func_003C56D8((s32)ship->m, (s32)&u.s.d, 0);
                    }
                    func_003C4C60((f32 *)ship->m, (f32 *)&ship->m[3]);
                    if (func_0038D2E0(&D_001A4BE0.fB0, &ship->pos) < 100.0f) {
                        sign = 1.0f;
                        if (0.0f < D_001A4BE0.fB0.w) sign = -1.0f;
                        vec_sub_ba(&u.s.e, &u.s.v, &ship->pos);
                        func_0038D348(&u.s.e, &u.s.e, sign);
                        u.s.d = u.s.v;
                        func_0038D200((f32 *)&u.s.o, &u.s.e, 1.0f);
                        vec_add_ab(&u.s.o, &u.s.o, &ship->pos);
                        if (func_003D4068_003A5CC0(&u.s.o, &u.s.d, 2, (s32)ship, 0) != 0) {
                            *(u128_t *)&ship->pos = D_00227660[0];
                        } else {
                            ship->pos = u.s.d;
                        }
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        ((void (*)(void *, void *, s32))func_003C5608)(ship, &u.s.v, 0);
                        func_003C56D8((s32)ship->m, (s32)&u.s.v, 0);
                    }
                    func_003C4C60((f32 *)ship->m, (f32 *)&ship->m[3]);
                    if (func_0038D2E0(&D_001A4BE0.fB0, &ship->pos) < 100.0f) {
                        func_003C4158_003A5CC0(&ship->pos, &ship->pos, 0, 0, 0.5f);
                    }
                }
            } else {
                ground_z = func_003C40E8_003A5CC0(&ship->pos, 0, 0, 0.5f);
                if (ground_z != 0.0f) {
                    ship->pos.z = ground_z;
                } else {
                    has_ground = 0;
                }
            }
            func_0038D950(&D_0016C650, ship->m);
            D_0016C650.r[3] = ship->pos;
            if (has_ground) {
                func_0038D348(&u.s.v, &ship->m[2], D_001D6F6C);
                vec_add_ab(&ship->pos, &ship->pos, &u.s.v);
            }
            D_001D6F70 = ship->pos.z;
        }
        func_003C6A38(ship, &D_0022D900, 0, 0, &D_001D6F30, &D_001D6F40, &D_001D6F00, D_001D6F60,
                      &D_001D6F50, &D_001D6F10, &D_001D6F20);
    }
    look_target = 0;
    if (D_001D5B94 == 0) {
        func_0038D230(&u.s.v, ship, 0.0009765625f);
        u.s.v.w += 1.0f;
        if (func_0038E000(&u.s.v, 50.0f) == -1) return;
        if (D_001D5B94 == 0) {
            hit = 0;
            if (func_0038D318(&ship->pos, &D_001A4BE0.f80) < 6.0f) {
                if (ship->fBC != 0) {
                    V4_003A5CC0 *pv = &u.s.v;      /* the probe point, tried twice */
                    *(u128_t *)&u.s.v = *(u128_t *)&D_001A4BE0.fE0;
                    u.s.v.z += 2.0f;
                    if (func_003D4068_003A5CC0(&D_001A4BE0.fE0, pv, 0, D_001A4BE0.f25C0, 0) != 0) {
                        hit = 1;
                    } else {
                        vec_sub_ab(&u.s.d, &ship->pos, &D_001A4BE0.f80);
                        u.s.d.z = 0.0f;
                        func_0038D348(&u.s.d, &u.s.d, 0.4f);
                        vec_add_ab(&u.s.v, &u.s.v, &u.s.d);
                        hit = func_003D4068_003A5CC0(&D_001A4BE0.fE0, pv, 0, D_001A4BE0.f25C0, 0) != 0;
                    }
                } else {
                    *(u128_t *)&u.s.v = *(u128_t *)&D_001A4BE0.fE0;
                    u.s.v.z += 2.0f;
                    hit = func_003D4068_003A5CC0(&D_001A4BE0.fE0, &u.s.v, 0, D_001A4BE0.f25C0, 0) != 0;
                }
            }
            ship->fBC = hit;
            if (ship->fBC != 0 && D_001D5BEC == 0) {
                func_003C4558(&D_0022D900.f8, D_001D6F74, D_001D6F70 + 0.75f, 0.00080000004f, 0.00080000004f, 0.020000001f);
            } else {
                func_003C4558(&D_0022D900.f8, D_001D6F74, D_001D6F70, 0.00080000004f, 0.00080000004f, 0.020000001f);
            }
        }
    }
    /* Matrix of joint 1: the parts take its rotation, and in game states 2 and 6 its position
       plus an offset. */
    func_003C3278((u8 *)ship, 1, (u8 *)&u.m);
    joint_pos = u.m.r[3];
    if (skip_aim == 0 && D_001D545C == 11) {
        w.aim.at.x = 526.922f;
        w.aim.at.y = 200.0f;
        w.aim.at.z = 819.262f;
        sign = 1.0f;
        if (0.0f < D_001A4BE0.fB0.w) sign = -1.0f;
        vec_sub_ab(&w.aim.dir, &w.aim.at, &ship->pos);
        func_0038D348(&w.aim.dir, &w.aim.dir, sign);
        func_0038D200((f32 *)&w.aim.dir, &w.aim.dir, -1.0f);
        func_003C56D8((s32)ship->m, (s32)&w.aim.dir, 0);
        func_003C4C60((f32 *)ship->m, (f32 *)&ship->m[3]);
    }
    for (k = 0; D_0022D8B0_003A5CC0[k] != 0; k++) {
        u8 *part_pvars;

        if (ship->f34 & 1) {
            D_0022D8B0_003A5CC0[k]->f98 = 0;
            D_0022D8B0_003A5CC0[k]->f34 |= 0x41;
        } else {
            D_0022D8B0_003A5CC0[k]->f34 &= ~0x41;
            D_0022D8B0_003A5CC0[k]->f98 = D_0022D8B0_003A5CC0[k]->f24->f10;
        }
        w.ch.pos = D_0022D8B0_003A5CC0[k]->pos;
        w.ch.rot = D_0022D8B0_003A5CC0[k]->m[3];
        D_0022D8B0_003A5CC0[k]->pos = ship->pos;
        func_0038D970(D_0022D8B0_003A5CC0[k]->m, &u.m);
        if (D_001D5B94 == 2 || D_001D5B94 == 6) {
            func_0038D3E0(&w.ch.tmp, &D_001D6F80, D_0022D8B0_003A5CC0[k]->m);
            vec_add_ab(&D_0022D8B0_003A5CC0[k]->pos, &joint_pos, &w.ch.tmp);
        }
        func_003C4C60((f32 *)D_0022D8B0_003A5CC0[k]->m, (f32 *)&D_0022D8B0_003A5CC0[k]->m[3]);
        func_003C8190(D_0022D8B0_003A5CC0[k]);
        part_pvars = D_0022D8B0_003A5CC0[k]->f68;
        vec_sub_ba(&w.ch.tmp, &D_0022D8B0_003A5CC0[k]->pos, &w.ch.pos);
        if (func_003C5110_003A5CC0((unsigned char *)D_0022D8B0_003A5CC0[k]) != 0) {
            func_003C5160_003A5CC0(part_pvars + 0x30, &w.ch.tmp, &w.ch.rot, &D_0022D8B0_003A5CC0[k]->m[3]);
        }
        if (D_001A4BE0.f360 >= 2 && D_001A4BE0.f35C == D_0022D8B0_003A5CC0[k]) {
            look_target = &D_001A4BE0.f80;
        }
        if (D_001D5B94 != 0) {
            D_0022D8B0_003A5CC0[k]->f98 = 0;
            ship->f98 = 0;
        } else if (ship->f98 != 0) {
            D_0022D8B0_003A5CC0[k]->f98 = D_0022D8B0_003A5CC0[k]->f24->f10;
        }
    }
    if (D_001D545C == 12 || D_001D545C == 18) {
        ship->m[3].x = 0.0f;
        ship->m[3].y = 0.0f;
    } else if (D_001D5B94 == 0) {
        func_003C6D48(ship, &D_0022D900, look_target);
    }
}
/* localdecomp:end func_003A5CC0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A6540);
