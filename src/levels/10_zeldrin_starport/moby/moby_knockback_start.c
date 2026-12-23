#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003B9570 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9570;

typedef struct {
    s32 id;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    f32 g;
} Out_3B9570;

extern s32 D_001D673C;
__asm__(".extern D_001D673C, 4");

extern s32 func_003C6068(void *, s32, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void func_L10_003B9078(void *, s32, s32, s32);
extern void func_003C4A40(void *, void *);
extern f32 func_003C50E8(void *, void *, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_003C4E80(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void fe_func_003C6368(void *, void *, void *, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* Starts a knockback reaction of the given grade: picks an animation and its speeds (class data,
   or the fallbacks in knock), starts the hit flash and computes the launch velocity and facing
   from direction. Returns 1 if a reaction started. */
s32 func_L10_003B9570(u8 *moby, u8 *knock, u8 *direction, s32 grade) {
    V4_3B9570 work[4];
    Out_3B9570 motion;
    s32 started;
    f32 f20;
    f32 f21;

    motion.c = *(f32 *)(knock + 0x24);
    motion.d = *(f32 *)(knock + 0x28);
    motion.a = *(f32 *)(knock + 0x1C);
    motion.b = *(f32 *)(knock + 0x20);
    started = 1;
    motion.g = *(f32 *)(knock + 0x2C);
    switch (grade) {
    default:
    case 1:
        knock[7] = 0xFF;
        break;
    case 2:
        knock[7] = 0xFF;
        if (moby[0x95] != 5) {
            if (func_003C6068(moby, 0, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                func_L10_003B9078(moby, motion.id, 3, 2);
            } else if (func_003C6068(moby, 1, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
            } else if (knock[0x11] != 0xFF) {
                motion.a = motion.a * 0.5f;
                motion.b = motion.b * 0.5f;
                motion.e = (f32) * (s8 *)(knock + 0x6C);
                motion.f = (f32) * (s8 *)(knock + 0x6D);
                func_L10_003B9078(moby, knock[0x11], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 3:
        knock[7] = 0xFF;
        if (moby[0x95] != 5) {
            if (func_003C6068(moby, 1, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                func_L10_003B9078(moby, motion.id, 0, 2);
            } else if (func_003C6068(moby, 0, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                func_L10_003B9078(moby, motion.id, 3, 2);
            } else if (knock[0x12] != 0xFF) {
                motion.a = motion.a * 0.75f;
                motion.b = motion.b * 0.75f;
                motion.e = (f32) * (s8 *)(knock + 0x6E);
                motion.f = (f32) * (s8 *)(knock + 0x6F);
                func_L10_003B9078(moby, knock[0x12], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 6:
        knock[7] = 0xFF;
        if (moby[0x95] != 5 && func_003C6068(moby, 5, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
            func_L10_003B9078(moby, motion.id, 0, 2);
        } else {
            started = 0;
        }
        break;
    case 4:
        *(u16 *)(knock + 0x38) |= 1;
        knock[7] = 0xFF;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        if (moby[0x95] != 5) {
            if (func_003C6068(moby, 3, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                func_L10_003B9078(moby, motion.id, 3, 2);
            } else if (knock[0x16] != 0xFF) {
                motion.e = (f32) * (s8 *)(knock + 0x72);
                motion.f = (f32) * (s8 *)(knock + 0x73);
                func_L10_003B9078(moby, knock[0x16], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 5:
        *(u16 *)(knock + 0x38) |= 2;
        knock[7] = 0xFF;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        if (moby[0x95] != 5) {
            if (func_003C6068(moby, 4, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                func_L10_003B9078(moby, motion.id, 0, 2);
            } else if (knock[0x17] != 0xFF) {
                motion.a = motion.a * 1.5f;
                motion.b = motion.b * 1.5f;
                motion.e = (f32) * (s8 *)(knock + 0x72);
                motion.f = (f32) * (s8 *)(knock + 0x73);
                func_L10_003B9078(moby, knock[0x17], 0, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        *(f32 *)(knock + 0x90) = 0.12566371f;
        *(f32 *)(knock + 0x94) = 0.50265485f;
        break;
    }
    func_003C4A40(moby, knock);
    if (grade != 1 && started != 0) {
    if (D_001D673C != 0) {
        f21 = 1.0f;
        f20 = func_003C50E8(moby, direction, 0);
        if (f20 < f21) {
            f20 = f21;
        }
        func_003C5180(moby + 0x10, &work[1], 0);
        func_0038CF68(&work[3], direction, -1.0f);
        func_003C4E80(&work[3], knock + 0x64);
        {
            f32 d = func_0038CE68(&work[1], direction);
            func_0038CF68(&work[2], &work[1], d);
        }
        vec_sub_ab(direction, direction, &work[2]);
        if (func_0038CEA8(direction) < f21) {
            func_0038CF68(direction, direction, f21);
        }
        func_0038CE20(knock + 0x80, direction, motion.a);
        func_0038CF68(&work[2], &work[1], -motion.b * f20);
        vec_add_ab(knock + 0x80, knock + 0x80, &work[2]);
    } else {
        fe_func_003C6368(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
        f20 = 1.0f;
        if (func_0038CED8(direction) < f20) {
            func_0038CFB8(direction, direction, f20);
        }
        if (*(f32 *)(direction + 8) < f20) {
            *(f32 *)(direction + 8) = f20;
        }
        *(f32 *)(knock + 0x80) = *(f32 *)direction * motion.a;
        *(f32 *)(knock + 0x84) = *(f32 *)(direction + 4) * motion.a;
        *(f32 *)(knock + 0x88) = *(f32 *)(direction + 8) * motion.b;
        *(f32 *)(knock + 0x64) = func_0038DAB8(func_0038D160(*(f32 *)direction, *(f32 *)(direction + 4)), 3.14159f);
    }
    if (knock[0x76] != 0 && grade < 4) {
        *(f32 *)(knock + 0x4C) = 0.0f;
        *(f32 *)(knock + 0x50) = 0.0f;
        *(f32 *)(knock + 0x54) = -1.0f;
        *(f32 *)(knock + 0x60) = -1.0f;
    } else {
        *(f32 *)(knock + 0x54) = motion.e;
        *(f32 *)(knock + 0x60) = motion.f;
        *(f32 *)(knock + 0x4C) = motion.c;
        *(f32 *)(knock + 0x50) = motion.d;
        *(f32 *)(knock + 0x2C) = motion.g;
    }
    return 1;
    }
    return 0;
}

/* localdecomp:end func_L10_003B9570 */

/* localdecomp:start func_L10_003B9D28 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9D28;
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 D_L10_001E8918[];

/* Returns 1 if the line from the weapon moby to the target point is clear, or what it hits is
   the target itself. */
s32 func_L10_003B9D28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3B9D28 muzzle;
    V4_3B9D28 target_point;
    s32 hit_moby;
    s32 r;

    func_003C2F58(*(void **)(pvars + 0x2DC), 0, &muzzle);
    target_point = *(V4_3B9D28 *)(pvars + 0x220);
    if (func_003D3CB0(&muzzle, &target_point, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = D_L10_001E8918[0];
    if (hit_moby != 0 && hit_moby == *(s32 *)(pvars + 0x230)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L10_003B9D28 */

/* localdecomp:start func_L10_003B9DB0 */
typedef int u128_t_3B9DB0 __attribute__((mode(TI)));
typedef struct P_3B9DB0 {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
} P_3B9DB0;
typedef struct S_3B9DB0 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x3];
    u8 *f24;
    u8 pad2[0x4];
    f32 f2C;
    u8 pad3[0x1];
    u8 f31;
    u8 pad4[0x2];
    u16 f34;
    u8 pad5[0xC];
    u8 f42;
    u8 f43;
    u8 pad6[0x1C];
    u8 f60;
    u8 pad7[0x7];
    P_3B9DB0 *f68;
    u8 pad8[0x8C];
    f32 fF8;
} S_3B9DB0;
typedef struct T_3B9DB0 { s16 f0; s16 f2; s32 f4; } T_3B9DB0;
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern u8 D_001CCFD0[];
extern u8 D_00142CBA[];
extern T_3B9DB0 D_L10_001DF034;
extern f32 D_L10_001DE780;
extern s32 D_L10_001DEC5C;
__asm__(".extern D_L10_001DE780, 4");
__asm__(".extern D_L10_001DF034, 16");

void func_L04_003E3618(void *);
void func_L05_003DD790(void *);
void func_L04_003E3978(void *);
s32 func_003A1798(void);
void func_L01_00419188(s32);
void func_L01_004F50C8(void *, void *, s32, s32);
void func_L01_003EB5E0(s32, s32);
s32 func_0039EC28(s32, s32);
void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
void func_L01_00451F60(s32, s32, s32);
void func_003C2880(void *);
void func_L01_0050FB40(s32, s32, f32);
s32 func_L01_004561B8(void *);
s32 func_0038CB00(void *);
s32 func_L01_0041A5B0(s32, s32);
f32 func_0038DAB8(f32, f32);
f32 func_L01_0040E570(void *, void *);

/* Update for a collectable: it spins in place until the hero comes within 5 units, then follows
   the hero while it is collected, gives items 0x1A and 7, saves the game and finally shows a
   help message and removes itself. */
void func_L10_003B9DB0(void *moby_ptr) {
    S_3B9DB0 *moby = moby_ptr;
    P_3B9DB0 *pvars;
    u8 *stream;
    u8 *hero_block;

    pvars = moby->f68;
    if (moby->f20 == 0) {
        if (D_00142CBA[0] != 0) {
            func_003C2880(moby);
            return;
        }
        moby->f2C = *(f32 *)(moby->f24 + 0x24) * D_L10_001DE780;
        *(u128_t_3B9DB0 *)pvars = *(u128_t_3B9DB0 *)((u8 *)moby + 0x10);
        pvars->f10 = moby->fF8;
        func_L01_004450F0(moby, 1, -1);
    }

    switch (moby->f20) {
    case 1:
        moby->fF8 = func_0038DAB8(moby->fF8, 0.090757132f);
        func_L04_003E3618(moby);
        if (func_L01_0040E570(D_001A4C60, (u8 *)moby + 0x10) < 25.0f) {
            func_L05_003DD790(moby);
        }
        break;
    case 2:
        stream = D_001CCFD0;
        if (*(s16 *)(stream + 0x76) == 0) {
            if (*(s16 *)(stream + 0x9E) == 3 && *(s16 *)(stream + 0x98) < 0x1B58) {
                if (func_L01_004561B8(moby)) {
                    func_003A1798();
                }
            }
        }
        hero_block = D_001A4BE0;
        *(s16 *)(hero_block + 0x1DC) = 3;
        D_L10_001DF034.f4 = 1;
        func_L04_003E3978(moby);
        *(u128_t_3B9DB0 *)((u8 *)moby + 0x10) = *(u128_t_3B9DB0 *)(hero_block + 0x80);
        *(u128_t_3B9DB0 *)((u8 *)moby + 0xF0) = *(u128_t_3B9DB0 *)(hero_block + 0x90);
        if (*(u32 *)(hero_block + 0xC08) & 2) {
            func_L01_0050FB40(0, 0, 25.0f);
        }
        if (moby->f42 == 1 && (moby->f60 & 2)) {
            if (moby->f43 != 0) {
                func_003C3A10((u8 *)moby, 0, 0, 0);
            }
            moby->f31 = 0;
            moby->f34 = moby->f34 | 1;
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        if (func_0038CB00((u8 *)pvars + 0x14) != 0) {
            func_L01_00419188(0x1A);
            func_L01_00419188(7);
            D_L10_001DEC5C = 0;
            func_L01_004F50C8(D_001A4C60, D_001A4C60 + 0x10, 0, 0);
            func_L01_003EB5E0(0, 0);
            func_0039EC28(0, -1);
            pvars->f14 = 0x32;
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_L01_00451F60(0x1B82, 0x64, 0);
        }
        if (func_0038CB00((u8 *)pvars + 0x14) != 0 && func_L01_0041A5B0(0x1426, 0x114) != 0) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B9DB0 */
