#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct S_00353598 {
    u8 pad_00[0x84];
    s32 f84[2];
} S_00353598;
/* localdecomp:start func_L36_00353598 */
__asm__(".extern D_L36_001DD7F0, 4");
__asm__(".extern D_L36_001DD7F4, 4");
__asm__(".extern D_L36_001DD810, 4");
__asm__(".extern D_L36_001DD814, 4");
__asm__(".extern D_L36_001DD818, 4");
__asm__(".extern D_L36_001DD81C, 4");
__asm__(".extern D_L36_001DD820, 4");
__asm__(".extern D_L36_001DD880, 4");
__asm__(".extern D_L36_001DD884, 4");
__asm__(".extern D_L36_001DD888, 4");
__asm__(".extern D_L36_001DD88C, 4");
__asm__(".extern D_L36_001DD890, 4");
__asm__(".extern D_L36_001DD894, 4");
__asm__(".extern D_L36_001DD8A0, 4");
__asm__(".extern D_L36_001DD8A4, 4");
__asm__(".extern D_L36_001DD8A8, 4");
__asm__(".extern D_L36_001DD8AC, 4");
__asm__(".extern D_L36_001DD8B0, 4");
__asm__(".extern D_L36_001DD8B4, 4");
__asm__(".extern D_L36_001DD8C4, 4");
__asm__(".extern D_L36_001DD8C8, 4");
__asm__(".extern D_L36_001DD8CC, 4");
__asm__(".extern D_L36_001DD8D0, 4");
__asm__(".extern D_L36_001DD8D4, 4");
__asm__(".extern D_L36_001DD8D8, 4");
__asm__(".extern D_L36_001DD8F8, 4");
__asm__(".extern D_L36_001DD8FC, 4");
__asm__(".extern D_L36_001DD900, 4");
__asm__(".extern D_L36_001DD904, 4");
extern f32 D_L36_001DD7F0;
extern s32 D_L36_001DD7F4;
extern f32 D_L36_001DD810;
extern f32 D_L36_001DD814;
extern f32 D_L36_001DD818;
extern f32 D_L36_001DD81C;
extern f32 D_L36_001DD820;
extern f32 D_L36_001DD880;
extern f32 D_L36_001DD884;
extern f32 D_L36_001DD888;
extern f32 D_L36_001DD88C;
extern f32 D_L36_001DD890;
extern f32 D_L36_001DD894;
extern s32 D_L36_001DD8A0;
extern s32 D_L36_001DD8A4;
extern f32 D_L36_001DD8A8;
extern f32 D_L36_001DD8AC;
extern f32 D_L36_001DD8B0;
extern s32 D_L36_001DD8B4;
extern f32 D_L36_001DD8C4;
extern f32 D_L36_001DD8C8;
extern f32 D_L36_001DD8CC;
extern s32 D_L36_001DD8D0;
extern f32 D_L36_001DD8D4;
extern s32 D_L36_001DD8D8;
extern f32 D_L36_001DD8F8;
extern f32 D_L36_001DD8FC;
extern f32 D_L36_001DD900;
extern f32 D_L36_001DD904;
extern u8 *D_L36_001DFC00;
extern u8 D_001A4BE0[];
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_L01_004395E0(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_003B1DB8(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_00456250(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L36_00355210(u8 *);
extern s32 func_L36_00355290(s32);
extern void func_003C2F58(u8 *, s32, u8 *);
extern void func_0038CE20(u8 *, u8 *, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2880(u8 *);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_L31_003494B0(void *, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_L36_00354D88(u8 *);
/* Update of the boss's robot body, which loses pieces as it is damaged. It walks toward the
   hero, turns, attacks, summons enemies, falls apart when destroyed and reassembles from its
   pieces when triggered. */
void func_L36_00353598(u8 *moby) {
    u8 *pvars;
    f32 anim_frame;
    vu0_v4 joint_pos;
    vu0_v4 step;
    u8 *step_ptr;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
    case 2:
        if (func_L01_004561B8(moby)) {
            if (moby[0x20] == 1) {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, (s32)D_L36_001DD814, D_L36_001DD7F4);
                }
            } else {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, (s32)D_L36_001DD81C, D_L36_001DD7F4);
                }
            }
        }
        *(f32 *)(moby + 0x48) = D_L36_001DD810;
        anim_frame = func_L01_004395E0(moby);
        if (!(moby[0x20] == 1 ? D_L36_001DD818 <= anim_frame : D_L36_001DD820 <= anim_frame)) {
            break;
        }
        if (fabs_asm(*(f32 *)(moby + 0x10) - *(f32 *)(D_001A4BE0 + 0x80)) > D_L36_001DD8C8) {
            func_L01_004450F0(moby, 3, -1);
        } else if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(moby + 0x10) < *(f32 *)(D_001A4BE0 + 0x80)
                                           : *(f32 *)(D_001A4BE0 + 0x80) < *(f32 *)(moby + 0x10)) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            func_003C3A10(moby, 8, (s32)D_L36_001DD814, D_L36_001DD7F4);
        }
        break;
    /* State 0x42 is destroyed: hidden until triggered, then reassembled. */
    case 66:
        if (func_L01_004561B8(moby)) {
            *(u128_t *)(pvars + 0x50) = *(u128_t *)(moby + 0x10);
            func_L01_003B1DB8(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            *(s32 *)(pvars + 0x78) = D_L36_001DD8A4;
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        func_0038CAD0(pvars + 0x78);
        if (func_L01_00456250(moby)) {
            func_L01_00456230(moby, 0);
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            if (moby[0x94] != 10) {
                *(s32 *)(pvars + 0x78) = D_L36_001DD8B4;
            }
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, D_L36_001DD7F4);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(moby + 0x10) < *(f32 *)(D_001A4BE0 + 0x80)
                                    : *(f32 *)(D_001A4BE0 + 0x80) < *(f32 *)(moby + 0x10)) {
            func_L01_004450F0(moby, 10, -1);
        }
        if (func_0038CAD0(pvars + 0x78)) {
            if (func_003824E0(0.0f, 1.0f) < D_L36_001DD8D4) {
                func_L01_004450F0(moby, 7, -1);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 0:
        func_L36_00355210(moby);
        func_L01_004450F0(moby, 11, -1);
        break;
    case 4: {
        u8 *h;
        u8 *h2;
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 6) {
                func_003C3A10(moby, 6, 0, D_L36_001DD7F4);
            }
        }
        *(f32 *)(moby + 0x48) = D_L36_001DD904 * func_0038CEA8(pvars + 0x60);
        if (*(s32 *)(pvars + 0x70) != 0 ? (h = D_001A4BE0, *(f32 *)(moby + 0x10) < *(f32 *)(h + 0x80))
                                    : (h = D_001A4BE0, *(f32 *)(h + 0x80) < *(f32 *)(moby + 0x10))) {
            func_L01_004450F0(moby, 10, -1);
        }
        h2 = D_001A4BE0;
        if (*(f32 *)(h2 + 0x80) + D_L36_001DD8C8 < *(f32 *)(moby + 0x10)) {
            *(f32 *)(pvars + 0x60) = *(f32 *)(pvars + 0x60) - D_L36_001DD7F0;
        } else if (*(f32 *)(moby + 0x10) < *(f32 *)(h2 + 0x80) - D_L36_001DD8C8) {
            *(f32 *)(pvars + 0x60) = *(f32 *)(pvars + 0x60) + D_L36_001DD7F0;
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    /* Reassembly: each loose piece covers an equal share of the remaining gap every frame. */
    case 5: {
        s32 i;
        s32 j;
        u8 **q;
        u8 **p;
        u8 *w;
        u16 h;
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0x78) = D_L36_001DD8A0;
        }
        q = (u8 **)(pvars + 0x8C);
        i = 0;
        w = pvars + 0x78;
        step_ptr = (u8 *)&step;
        p = q;
        for (; i < 12; i++, p++) {
            if (*p != 0) {
                func_003C2F58(moby, func_L36_00355290(i), (u8 *)&joint_pos);
                vec_sub_ab(&step, &joint_pos, *p + 0x10);
                func_0038CE20(step_ptr, step_ptr, 1.0f / (f32) * (s32 *)(pvars + 0x78));
                vec_add_ab(*p + 0x10, *p + 0x10, &step);
                *(f32 *)(*p + 0xF4) = func_0038DB00(*(f32 *)(*p + 0xF4), *(f32 *)(*(u8 **)(*p + 0x68) + 0x58));
            }
        }
        if (func_0038CAD0(w)) {
            h = *(u16 *)(moby + 0x34) & 0xFFBE;
            *(u16 *)(moby + 0x34) = h;
            *(u16 *)(moby + 0x34) = h | (*(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            for (j = 11, p = q; j >= 0; j--, p++) {
                if (*p != 0) {
                    func_003C2880(*p);
                    *p = 0;
                }
            }
            func_L36_00355210(moby);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    }
    case 6:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, D_L36_001DD7F4);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        if (moby[0x60] & 2) {
            if (moby[0x43] == 2) {
                func_003C3A10(moby, 4, 0, D_L36_001DD7F4);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, D_L36_001DD7F4);
            }
            *(s32 *)(pvars + 0x78) = D_L36_001DD8D8;
            *(s32 *)(pvars + 0x74) = 0;
        }
        *(f32 *)(moby + 0x48) = (moby[0x43] == 10) ? 1.0f : D_L36_001DD8CC;
        if (func_0038CAD0(pvars + 0x78)) {
            if (*(s32 *)(pvars + 0x74) < D_L36_001DD8D0) {
                func_L31_003494B0(D_L36_001DFC00 + (((S_00353598 *)pvars)->f84[*(s32 *)(pvars + 0x74) % 2] << 7) + 0x30, -1);
                *(s32 *)(pvars + 0x78) = D_L36_001DD8D8;
                *(s32 *)(pvars + 0x74) = *(s32 *)(pvars + 0x74) + 1;
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] == 11) {
                func_003C3A10(moby, 3, 0, 0);
                func_L01_004450F0(moby, 3, -1);
            } else if (*(s32 *)(pvars + 0x74) >= D_L36_001DD8D0) {
                func_003C3A10(moby, 11, 0, 0);
            } else if (moby[0x43] != 10) {
                func_003C3A10(moby, 10, 0, 0);
            }
        }
        break;
    case 8:
    case 9:
        if (func_L01_004561B8(moby)) {
            if (moby[0x20] == 9) {
                if (moby[0x43] != 13) {
                    func_003C3A10(moby, 13, (s32)D_L36_001DD890, 0);
                }
            } else {
                if (moby[0x43] != 13) {
                    func_003C3A10(moby, 13, (s32)D_L36_001DD888, 0);
                }
            }
        }
        *(f32 *)(moby + 0x48) = (moby[0x20] == 9) ? D_L36_001DD880 : D_L36_001DD884;
        anim_frame = func_L01_004395E0(moby);
        if (!(moby[0x20] == 9 ? D_L36_001DD894 <= anim_frame : D_L36_001DD88C <= anim_frame)) {
            break;
        }
        if (moby[0x20] == 9) {
            if (*(s32 *)(pvars + 0x70) != 0 ? *(f32 *)(D_001A4BE0 + 0x80) < *(f32 *)(moby + 0x10)
                                        : *(f32 *)(moby + 0x10) < *(f32 *)(D_001A4BE0 + 0x80)) {
                func_L01_004450F0(moby, 2, -1);
            } else {
                func_L01_004450F0(moby, 3, -1);
            }
        } else {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 7) {
                func_003C3A10(moby, 7, 0, D_L36_001DD7F4);
            }
        }
        if (func_L01_0044E1B8(moby, D_L36_001DD900)) {
            *(s32 *)(pvars + 0x70) = *(s32 *)(pvars + 0x70) == 0;
            if (*(s32 *)(pvars + 0x70) != 0) {
                *(f32 *)(moby + 0xF8) = D_L36_001DD8A8;
            } else {
                *(f32 *)(moby + 0xF8) = D_L36_001DD8AC;
            }
            func_L01_004450F0(moby, moby[0x94], -1);
            if (moby[0x20] == 4) {
                if (moby[0x43] != 6) {
                    func_003C3A10(moby, 6, 0, 0);
                }
            } else if (moby[0x20] == 3) {
                if (moby[0x43] != moby[0x20]) {
                    func_003C3A10(moby, 3, 0, 0);
                }
            }
        }
        break;
    case 11:
        if (func_L01_004561B8(moby)) {
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, D_L36_001DD7F4);
            }
        }
        if (func_L01_00456250(moby)) {
            func_L01_00456230(moby, 0);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    }
    if (moby[0x20] == 4) {
        func_L31_003478E8(moby, moby + 0x10, pvars + 0x60, D_L36_001DD8B0, D_L36_001DD8C4, D_L36_001DD8FC, D_L36_001DD8FC,
                          D_L36_001DD8FC, D_L36_001DD8F8, 0.0f, 0);
    } else {
        func_L31_003478E8(moby, moby + 0x10, pvars + 0x60, D_L36_001DD8B0, D_L36_001DD8C4, 0.0f, 0.0f, 0.0f, D_L36_001DD8F8,
                          0.0f, 0);
    }
    func_L36_00354D88(moby);
}
/* localdecomp:end func_L36_00353598 */

/* localdecomp:start func_L36_00353F58 */
__asm__(".extern D_L36_001DD908, 4");
extern f32 D_L36_001DD908;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_0038D308(u8 *, u8 *);
extern void func_003C7DD8(u8 *);
extern void func_003C29B0(u8 *);
extern void func_003C6FE0(u8 *);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(u8 *, u8 *, f32);
extern void func_L36_00354B28(u8 *);
extern void func_L36_003540D8(u8 *);
/* Spawns a loose piece of the body: a copy of the parent showing only the given mesh part, with
   the given velocity (slightly randomized) and spin. Returns it, or 0. */
u8 *func_L36_00353F58(u8 *parent, void *velocity, s32 part, f32 spin) {
    u8 *piece;
    u8 *pvars;
    u8 *parent_pvars;
    u16 mode_bits;
    s32 mesh_mask;
    piece = func_003C24B0(*(s16 *)(parent + 0xAA), 0x80);
    if (piece == 0 || parent == 0) {
        return 0;
    }
    func_L01_00456160(piece, parent);
    func_0038D308(piece + 0xC0, piece + 0xF0);
    *(f32 *)(piece + 0x2C) = *(f32 *)(*(u8 **)(piece + 0x24) + 0x24) * (*(f32 *)(parent + 0x2C) / *(f32 *)(*(u8 **)(parent + 0x24) + 0x24));
    func_003C7DD8(piece);
    mode_bits = *(u16 *)(piece + 0x34);
    mesh_mask = 1 << part;
    *(s32 *)(piece + 0x98) = 0;
    mode_bits |= 0x100;
    mesh_mask |= 0x8000;
    mode_bits &= 0xFFDF;
    *(u8 *)(piece + 0x43) = 0;
    *(u8 *)(piece + 0x42) = 0;
    *(u16 *)(piece + 0x34) = mode_bits;
    *(u16 *)(piece + 0x7C) = mesh_mask;
    func_003C29B0(piece);
    *(s32 *)(piece + 0x48) = 0;
    *(s32 *)(piece + 0x44) = 0;
    func_003C6FE0(piece);
    *(u128_t *)(piece + 0x10) = *(u128_t *)(parent + 0x10);
    parent_pvars = *(u8 **)(parent + 0x68);
    func_L01_0043B9E8(piece, *(u8 *)(parent_pvars + 0x44), *(u8 *)(parent_pvars + 0x45), *(u8 *)(parent_pvars + 0x46));
    pvars = *(u8 **)(piece + 0x68);
    *(u128_t *)(pvars + 0x20) = *(u128_t *)velocity;
    func_0038CE20(velocity, velocity, func_003824E0(1.0f - D_L36_001DD908, D_L36_001DD908 + 1.0f));
    *(u128_t *)(pvars + 0x30) = *(u128_t *)velocity;
    *(s32 *)(pvars + 0x4C) = part;
    *(f32 *)(pvars + 0x58) = spin;
    *(s32 *)(pvars + 0x40) = 0;
    *(u16 *)(pvars + 0x44) = 0;
    *(s32 *)(pvars + 0x54) = 0;
    *(s32 *)(pvars + 0x5C) = 0;
    func_L36_00354B28(piece);
    *(void **)(piece + 0x64) = func_L36_003540D8;
    return piece;
}
/* localdecomp:end func_L36_00353F58 */

/* localdecomp:start func_L36_003540D8 */
__asm__(".extern D_L36_001DD910, 4");
__asm__(".extern D_L36_001DD90C, 4");
__asm__(".extern D_L36_001DD914, 4");
extern f32 D_L36_001DD910;
extern f32 D_L36_001DD90C;
extern f32 D_L36_001DD914;
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L36_00354648(u8 *);
extern void func_L36_00354288(u8 *);
extern void func_L30_0034CB68(u8 *, void *, s32, s32, f32, f32, u128_t *, s32);

typedef struct {
    u128_t pos;
    u8 pad10[0x10];
    vu0_v4 vel;
    u8 pad30[0x16];
    s16 h46;
    u8 pad48[8];
    f32 f50;
    u8 pad54[8];
    s32 i5C;
} S_003540D8;

/* Update of a loose piece: fades it by distance to the hero while free, runs its physics unless
   it is being held, and lets it hurt the hero while thrown. */
void func_L36_003540D8(u8 *moby) {
    S_003540D8 *pvars = *(S_003540D8 **)(moby + 0x68);
    vu0_v4 v;
    vu0_v4 w;
    u8 *hero;

    /* 0x5C is the piece mode: 0 free, 1 held by the boss, 2 thrown. */
    if (pvars->i5C == 0) {
        hero = D_001A4BE0;
        *(u128_t *)&v = pvars->pos;
        v.y = *(f32 *)(hero + 0x84);
        moby[0x23] = (D_L36_001DD910 + (1.0f - D_L36_001DD910) *
                    (1.0f < func_0038CF00(hero + 0x80, &v) / D_L36_001DD90C
                         ? 1.0f
                         : func_0038CF00(hero + 0x80, &v) / D_L36_001DD90C)) * 128.0f;
    } else {
        moby[0x23] = 128.0f < moby[0x23] + 1.0f ? 128.0f : moby[0x23] + 1.0f;
    }
    if (pvars->i5C != 1) {
        if (pvars->h46 != 0) {
            func_L36_00354648(moby);
        } else {
            func_L36_00354288(moby);
        }
    }
    if (pvars->i5C == 2) {
        func_0038CF68(&w, &pvars->vel, 1.0f);
        func_L30_0034CB68(moby, &w, 1, -1, D_L36_001DD914, pvars->f50, &pvars->pos, 0);
    }
}
/* localdecomp:end func_L36_003540D8 */

/* localdecomp:start func_L36_00354288 */
__asm__(".extern D_L36_001DD918, 4");
__asm__(".extern D_L36_001DD830, 4");
__asm__(".extern D_L36_001DD924, 4");
__asm__(".extern D_L36_001DD8B0, 4");
__asm__(".extern D_L36_001DD874, 4");
__asm__(".extern D_L36_001DD928, 4");
__asm__(".extern D_L36_001DD91C, 4");
__asm__(".extern D_L36_001DD828, 4");
__asm__(".extern D_L36_001DD920, 4");
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    vu0_v4 vel;
    u8 pad30[0x20];
    f32 f50;
    f32 f54;
    f32 f58;
    s32 i5C;
} S_354288;
extern f32 D_L36_001DD918;
extern f32 D_L36_001DD830;
extern f32 D_L36_001DD924;
extern f32 D_L36_001DD8B0;
extern f32 D_L36_001DD874;
extern f32 D_L36_001DD928;
extern f32 D_L36_001DD91C;
extern f32 D_L36_001DD828;
extern f32 D_L36_001DD920;
extern vu0_v4 D_L36_001E9560;
extern vu0_v4 D_L36_001E2660;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L36_00348BB8(u8 *, f32 *, f32, f32, f32);
/* Physics of a one-point piece: falls under gravity, and on hitting something bounces and rolls,
   turning speed along the surface into spin until it comes to rest. */
void func_L36_00354288(u8 *moby) {
    S_354288 *pvars = *(S_354288 **)(moby + 0x68);
    vu0_v4 to_contact;
    vu0_v4 normal_vel;
    vu0_v4 slide_vel;
    vu0_v4 side;
    vu0_v4 axis;
    vu0_v4 old;
    vu0_v4 dd;
    f32 v;
    f32 w;
    f32 x;
    s32 hit;

    func_L36_00354B28(moby);
    hit = func_L01_003FB640(pvars, 2, moby, pvars->f50);
    vec_sub_ab(&to_contact, &D_L36_001E9560, &pvars->pos);
    to_contact.y = 0.0f;
    if (hit == 0 || func_0038CE68(&to_contact, &pvars->vel) < D_L36_001DD918) {
        if (pvars->i5C != 2) {
            pvars->vel.z = pvars->vel.z + D_L36_001DD8B0;
        }
        vec_add_ab(moby + 0x10, moby + 0x10, &pvars->vel);
        func_L36_00354B28(moby);
        old = pvars->pos;
        func_L36_00348BB8(moby, (f32 *)pvars, 0.0f, pvars->f58, 0.0f);
        func_L36_00354B28(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(moby + 0x10, moby + 0x10, &dd);
        return;
    }
    pvars->i5C = 0;
    if (func_0038CEA8(&pvars->vel) < D_L36_001DD830) {
        if (0.0f < to_contact.x * pvars->f58 && fabs_asm(to_contact.z) < D_L36_001DD924 * fabs_asm(to_contact.x)) {
            pvars->f58 = -pvars->f58;
            return;
        }
        old = pvars->pos;
        func_L36_00348BB8(moby, (f32 *)pvars, 0.0f, pvars->f58, 0.0f);
        func_L36_00354B28(moby);
        vec_sub_ab(&dd, &old, &pvars->pos);
        vec_add_ab(moby + 0x10, moby + 0x10, &dd);
        *(f32 *)(moby + 0x10) = *(f32 *)(moby + 0x10) + pvars->f58 * pvars->f50;
        v = pvars->f58;
        if (0.0f < v) {
            w = v - D_L36_001DD874;
            x = (w < 0.0f) ? 0.0f : w;
        } else {
            w = v + D_L36_001DD874;
            x = (0.0f < w) ? 0.0f : w;
        }
        pvars->f58 = x;
        pvars->f54 = pvars->f54 + 1.0f;
        if (fabs_asm(to_contact.x) > fabs_asm(to_contact.z) || 0.0f < to_contact.x) {
            pvars->vel.z = pvars->vel.z + D_L36_001DD8B0;
        }
        return;
    }
    func_0038CE20((u8 *)&normal_vel, (u8 *)&to_contact, func_0038CE68(&to_contact, &pvars->vel) / func_0038CE68(&to_contact, &to_contact));
    vec_sub_ab(&slide_vel, &pvars->vel, &normal_vel);
    func_0038CE90(&side, &D_L36_001E2660, &normal_vel);
    func_0038CF68(&side, &side, 1.0f);
    axis = side;
    func_0038CE20((u8 *)&side, (u8 *)&side, D_L36_001DD928 * pvars->f58 * pvars->f50);
    vec_add_ab(&slide_vel, &side, &slide_vel);
    func_0038CE20((u8 *)&slide_vel, (u8 *)&slide_vel, 0.5f);
    pvars->f58 = D_L36_001DD91C * 0.5f * (pvars->f58 + D_L36_001DD928 * func_0038CE68(&axis, &slide_vel) / pvars->f50);
    func_0038CE20((u8 *)&normal_vel, (u8 *)&normal_vel, -D_L36_001DD828);
    func_0038CE20((u8 *)&slide_vel, (u8 *)&slide_vel, D_L36_001DD920);
    vec_add_ab(&pvars->vel, &normal_vel, &slide_vel);
    pvars->vel.y = 0.0f;
}
/* localdecomp:end func_L36_00354288 */

/* localdecomp:start func_L36_00354648 */
__asm__(".extern D_L36_001DD830, 4");
__asm__(".extern D_L36_001DD828, 4");
__asm__(".extern D_L36_001DD8B0, 4");
typedef struct {
    vu0_v4 pos[2];
    vu0_v4 vel[2];
    u8 pad40[0x10];
    f32 f50;
} S_354648;
extern f32 D_L36_001DD830;
extern f32 D_L36_001DD828;
extern f32 D_L36_001DD8B0;
extern vu0_v4 D_L36_001E9560;
typedef struct { u8 pad[0x20]; f32 x, y, z; } G_354648;
extern G_354648 D_L36_001E9540;
extern f32 D_001A4C64[];
extern void func_0038CE20(u8 *, u8 *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L36_00348BB8(u8 *, f32 *, f32, f32, f32);
/* Physics of a long piece with two end points: each end falls and bounces on its own, the
   distance between them is restored, and the moby follows their midpoint and angle. */
void func_L36_00354648(u8 *moby) {
    S_354648 *pvars = *(S_354648 **)(moby + 0x68);
    vu0_v4 old_mid;
    vu0_v4 new_mid;
    vu0_v4 d;
    vu0_v4 to_contact;
    vu0_v4 proj;
    vu0_v4 rest;
    vu0_v4 dir;
    vu0_v4 want;
    f32 old_angle;
    f32 length;
    f32 t;
    s32 i;
    s32 hit;

    func_L36_00354B28(moby);
    vec_add_ab(&old_mid, &pvars->pos[0], &pvars->pos[1]);
    func_0038CE20((u8 *)&old_mid, (u8 *)&old_mid, 0.5f);
    old_angle = func_0038D160(pvars->pos[1].z - pvars->pos[0].z, pvars->pos[1].x - pvars->pos[0].x);
    length = func_0038CF00(&pvars->pos[0], &pvars->pos[1]);
    for (i = 0; i < 2; i++) {
        vec_add_ab(&pvars->pos[i], &pvars->pos[i], &pvars->vel[i]);
        hit = func_L01_003FB640(&pvars->pos[i], 2, moby, pvars->f50);
        vec_sub_ab(&to_contact, &D_L36_001E9560, &pvars->pos[i]);
        if (hit != 0 && 0.0f < func_0038CE68(&to_contact, &pvars->vel[i])) {
            if (func_0038CEA8(&pvars->vel[i]) < D_L36_001DD830
                && fabs_asm(D_L36_001E9540.z - pvars->pos[i].z) > fabs_asm(D_L36_001E9540.x - pvars->pos[i].x)) {
                qzero(&pvars->vel[i]);
                func_0038CE20((u8 *)&pvars->vel[(i + 1) % 2], (u8 *)&pvars->vel[(i + 1) % 2], 0.95f);
            } else {
                t = func_0038CE68(&to_contact, &pvars->vel[i]);
                func_0038CE20((u8 *)&proj, (u8 *)&to_contact, t / func_0038CE68(&to_contact, &to_contact));
                vec_sub_ab(&rest, &pvars->vel[i], &proj);
                func_0038CE20((u8 *)&proj, (u8 *)&proj, -D_L36_001DD828);
                vec_add_ab(&pvars->vel[i], &proj, &rest);
            }
        } else {
            pvars->vel[i].z = pvars->vel[i].z + D_L36_001DD8B0;
        }
    }
    if (func_0038CF00(&pvars->pos[0], &pvars->pos[1]) != length) {
        pvars->pos[0].y = pvars->pos[1].y = D_001A4C64[0];
        vec_sub_ab(&dir, &pvars->pos[1], &pvars->pos[0]);
        func_0038CF68(&want, &dir, length);
        vec_sub_ab(&d, &want, &dir);
        func_0038CE20((u8 *)&d, (u8 *)&d, 0.5f);
        vec_add_ab(&pvars->pos[1], &pvars->pos[1], &d);
        func_0038CE20((u8 *)&d, (u8 *)&d, -0.5f);
        vec_add_ab(&pvars->pos[0], &pvars->pos[0], &d);
    }
    vec_add_ab(&new_mid, &pvars->pos[0], &pvars->pos[1]);
    func_0038CE20((u8 *)&new_mid, (u8 *)&new_mid, 0.5f);
    t = func_0038D160(pvars->pos[1].z - pvars->pos[0].z, pvars->pos[1].x - pvars->pos[0].x);
    vec_sub_ab(&d, &new_mid, &old_mid);
    vec_add_ab(moby + 0x10, moby + 0x10, &d);
    func_L36_00348BB8(moby, (f32 *)&new_mid, 0.0f, t - old_angle, 0.0f);
}
/* localdecomp:end func_L36_00354648 */

/* localdecomp:start func_L36_003549F0 */
extern f32 D_L36_001DD87C;
__asm__(".extern D_L36_001DD87C, 4");
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L36_00353F58(u8 *, void *, s32, f32);
/* Blows the destroyed body apart: spawns pieces for parts 6 to 11, stores them in the body's
   piece list and scatters their end points away from the hit. */
void func_L36_003549F0(u8 *moby, u8 *knockback, u8 *hit) {
    u8 *pvars;
    u8 **pieces;
    u8 *piece;
    u8 *point;
    vu0_v4 v;
    vu0_v4 velocity;
    s32 i;
    s32 j;
    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x80) = 0;
    pieces = (u8 **)(pvars + 0x8C);
    for (i = 6; i < 12; i++) {
        func_0038CF68(&velocity, knockback, D_L36_001DD87C * 0.5f);
        j = 1;
        piece = func_L36_00353F58(moby, &velocity, i, func_003824E0(-0.11309733f, 0.11309733f));
        *(u8 **)((s32)pieces + (i << 2)) = piece;
        point = *(u8 **)(piece + 0x68);
        do {
            vec_sub_ab(&v, point, hit);
            func_0038CF68(&v, &v, D_L36_001DD87C * 0.5f);
            vec_add_ab(point + 0x20, point + 0x20, &v);
            j--;
            point += 0x10;
        } while (j >= 0);
    }
}
/* localdecomp:end func_L36_003549F0 */

/* localdecomp:start func_L36_00354B28 */
__asm__(".extern D_L36_001DD840, 8");
extern f32 D_L36_001DD840[2];
extern f32 D_001A4C64[];
extern void func_003C2F58(u8 *, s32, u8 *);
extern void func_003C2880(u8 *);
/* Reads the joint positions for this piece's part into its one or two points, sets its collision
   radius, and shifts it onto the hero's y plane. */
void func_L36_00354B28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 y_shift;
    switch (*(u32 *)(pvars + 0x4C)) {
    case 2:
        func_003C2F58(moby, 0x8, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.85f;
        break;
    case 3:
        func_003C2F58(moby, 0xB, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.85f;
        break;
    case 4:
        func_003C2F58(moby, 0xD, pvars);
        func_003C2F58(moby, 0xE, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.75f;
        break;
    case 5:
        func_003C2F58(moby, 0x10, pvars);
        func_003C2F58(moby, 0x11, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.75f;
        break;
    case 6:
        func_003C2F58(moby, 0x3, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.8f;
        break;
    case 0:
    case 1:
    case 7:
        func_003C2F58(moby, 0x4, pvars);
        *(s16 *)(pvars + 0x46) = 0;
        *(f32 *)(pvars + 0x48) = 0.6f;
        break;
    case 8:
        func_003C2F58(moby, 0x5, pvars);
        func_003C2F58(moby, 0x6, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.65f;
        break;
    case 9:
        func_003C2F58(moby, 0x7, pvars);
        func_003C2F58(moby, 0x9, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 10:
        func_003C2F58(moby, 0xA, pvars);
        func_003C2F58(moby, 0xC, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 11:
        func_003C2F58(moby, 0xD, pvars);
        func_003C2F58(moby, 0xF, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 12:
        func_003C2F58(moby, 0x10, pvars);
        func_003C2F58(moby, 0x12, pvars + 0x10);
        *(s16 *)(pvars + 0x46) = 1;
        *(f32 *)(pvars + 0x48) = 0.5f;
        break;
    case 13:
        func_003C2880(moby);
        break;
    }
    *(f32 *)(pvars + 0x50) = D_L36_001DD840[*(s32 *)(pvars + 0x4C)];
    y_shift = D_001A4C64[0] - *(f32 *)(pvars + 4);
    *(f32 *)(moby + 0x14) = *(f32 *)(moby + 0x14) + y_shift;
    *(f32 *)(pvars + 4) = *(f32 *)(pvars + 4) + y_shift;
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + y_shift;
}
/* localdecomp:end func_L36_00354B28 */

/* localdecomp:start func_L36_00354D88 */
__asm__(".extern D_L36_001DD8B8, 4");
__asm__(".extern D_L36_001DD898, 4");
__asm__(".extern D_L36_001DD89C, 4");
__asm__(".extern D_L36_001DD8A8, 4");
__asm__(".extern D_L36_001DD8AC, 4");
__asm__(".extern D_L36_001DD8C0, 4");
__asm__(".extern D_L36_001DD8E0, 4");
__asm__(".extern D_L36_001DD8E4, 4");
__asm__(".extern D_L36_001DD8E8, 4");
__asm__(".extern D_L36_001DD8EC, 4");
__asm__(".extern D_L36_001DD8F0, 4");
__asm__(".extern D_L36_001DD8DC, 4");
__asm__(".extern D_L36_001DD8F4, 4");
__asm__(".extern D_L36_001DD824, 4");
__asm__(".extern D_L36_001DD8BC, 4");
extern s32 D_L36_001DD8B8;
extern f32 D_L36_001DD898;
extern f32 D_L36_001DD89C;
extern f32 D_L36_001DD8A8;
extern f32 D_L36_001DD8AC;
extern s32 D_L36_001DD8C0;
extern f32 D_L36_001DD8E0;
extern f32 D_L36_001DD8E4;
extern f32 D_L36_001DD8E8;
extern f32 D_L36_001DD8EC;
extern f32 D_L36_001DD8F0;
extern f32 D_L36_001DD8DC;
extern f32 D_L36_001DD8F4;
extern f32 D_L36_001DD824;
extern f32 D_L36_001DD8BC;
extern u8 D_L36_001D66B0[8];
extern u8 D_001A4BE0[];
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L36_003549F0(u8 *, u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L36_003553B8(u8 *, u8 *, f32, f32);
extern f32 func_L01_004395E0(u8 *);
extern void func_003C2F58(u8 *, s32, u8 *);
extern void func_L32_00347FE8(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
/* Handles hits on the body (health, sound, hit reaction, shedding or bursting), updates its
   loose pieces and hurts the hero with its limbs and attacks. */
void func_L36_00354D88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    vu0_v4 push;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 b;
    f32 anim_frame;
    s32 i;
    u8 *hero;

    func_0038CAD0(pvars + 0x7C);
    func_L01_0044ABD0(moby, pvars + 0x40);
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        *(u8 *)(moby + 0xA8) = 0xFF;
        if (0.0f < *(f32 *)(hit + 0x2C) && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) != 0x167E
            && *(u8 *)(moby + 0x20) != 0x42 && *(u8 *)(moby + 0x20) != 0xB && *(s32 *)(pvars + 0x7C) <= 0) {
            *(s32 *)(pvars + 0x7C) = D_L36_001DD8B8;
            *(f32 *)pvars = *(f32 *)pvars - *(f32 *)(hit + 0x2C);
            push = *(vu0_v4 *)(hit + 0x10);
            *(u8 *)(pvars + 0x47) = 0xFF;
            func_003C4A40(moby, pvars + 0x40);
            if (*(f32 *)pvars <= 0.0f) {
                func_003A52A0(5, 0, moby);
                func_L36_003549F0(moby, (u8 *)&push, hit);
                func_L01_004450F0(moby, 0x42, -1);
            } else if (*(u8 *)(moby + 0x20) != 2) {
                if (1.0f < *(f32 *)(hit + 0x2C)) {
                    func_003A52A0(6, 0, moby);
                    func_0038CF68(&push, &push, D_L36_001DD898);
                    if (*(u8 *)(moby + 0x20) != 2) {
                        func_L01_004450F0(moby, 9, -1);
                    }
                } else {
                    func_003A52A0(6, 0, moby);
                    func_0038CF68(&push, &push, D_L36_001DD89C);
                    if (*(u8 *)(moby + 0x20) != 2) {
                        func_L01_004450F0(moby, 8, -1);
                    }
                }
            }
            vec_add_ab(pvars + 0x60, pvars + 0x60, &push);
            func_L36_003553B8(moby, (u8 *)&push, *(f32 *)pvars + *(f32 *)(hit + 0x2C), *(f32 *)pvars);
        } else {
            func_L36_003553B8(moby, D_L36_001D66B0, *(f32 *)pvars, *(f32 *)pvars);
        }
    }
    if (*(u8 *)(moby + 0x20) != 5) {
        for (i = 0; i < 13; i++) {
            if (((u8 **)(pvars + 0x8C))[i] != 0) {
                func_L36_003540D8(((u8 **)(pvars + 0x8C))[i]);
            }
        }
    }
    if (*(s32 *)(pvars + 0x70) != 0) {
        *(f32 *)(moby + 0xF8) = D_L36_001DD8A8;
    } else {
        *(f32 *)(moby + 0xF8) = D_L36_001DD8AC;
    }
    hero = D_001A4BE0;
    *(f32 *)(moby + 0x14) = *(f32 *)(hero + 0x84);
    if (*(u8 *)(moby + 0x20) == 0x42 || *(u8 *)(moby + 0x20) == 9 || *(u8 *)(moby + 0x20) == 8) {
        return;
    }
    if (*(u8 *)(moby + 0x94) == 8 && *(u16 *)(moby + 0x96) < D_L36_001DD8C0) {
        return;
    }
    if (*(u8 *)(moby + 0x20) == 0xB) {
        return;
    }
    vec_sub_ab(&push, hero + 0x80, moby + 0x10);
    func_0038CF68(&push, &push, 1.0f);
    if ((u32)(*(u8 *)(moby + 0x20) - 1) < 2) {
        anim_frame = func_L01_004395E0(moby);
        if ((D_L36_001DD8E0 <= anim_frame && anim_frame <= D_L36_001DD8E4) || (D_L36_001DD8E8 <= anim_frame && anim_frame <= D_L36_001DD8EC)) {
            func_003C2F58(moby, 1, (u8 *)&a);
            func_003C2F58(moby, 0, (u8 *)&b);
            a.z = *(f32 *)(moby + 0x18) + D_L36_001DD8F0;
            vec_sub_ab(&c, &a, &b);
            func_0038CE20((u8 *)&c, (u8 *)&c, D_L36_001DD8DC);
            vec_add_ab(&a, &c, &b);
            func_L32_00347FE8(moby, &push, (f32)*(u8 *)(pvars + 0x15), D_L36_001DD8F4, 0, -1, 0, (s32)&a, 0);
        }
    }
    func_L32_00347FE8(moby, &push, (f32)*(u8 *)(pvars + 0x14), D_L36_001DD824, 5, 4, 0, 0, 0);
    func_L32_00347FE8(moby, &push, (f32)*(u8 *)(pvars + 0x14), D_L36_001DD8BC, 0xD, 0xF, 0, 0, 0);
    func_L32_00347FE8(moby, &push, (f32)*(u8 *)(pvars + 0x14), D_L36_001DD8BC, 0x10, 0x12, 0, 0, 0);
}
/* localdecomp:end func_L36_00354D88 */

/* localdecomp:start func_L36_00355210 */
extern u8 D_L36_001D66B0[8];
extern void func_L36_003553B8(u8 *, u8 *, f32, f32);
/* Resets the body to whole: all six breakable parts shown, no loose pieces, timers and velocity
   cleared. */
void func_L36_00355210(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 *slot;
    f32 health = *(f32 *)pvars;
    *(s32 *)(pvars + 0x80) = 0x3F;
    func_L36_003553B8(moby, D_L36_001D66B0, health, health);
    for (i = 12, slot = (s32 *)(pvars + 0xBC); i >= 0; i--) {
        *slot-- = 0;
    }
    *(s32 *)(pvars + 0x7C) = 0;
    *(s32 *)(pvars + 0x70) = 1;
    *(s32 *)(pvars + 0x74) = 0;
    *(s32 *)(pvars + 0x78) = 0;
    qzero(pvars + 0x60);
}
/* localdecomp:end func_L36_00355210 */
