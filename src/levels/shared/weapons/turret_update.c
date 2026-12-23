#include "common.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Vt003D1AA8;
typedef struct {
    s32 a;
    f32 b;
    s32 c;
    f32 d;
} Src_3D1EB8;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} G_003D1BE8;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} P_003D1BE8;

/* localdecomp:start func_L12_003D2E60 */
typedef struct {
    u8 pad0[0x40];
    f32 height;
    u8 pad44[0x130 - 0x44];
    u8 target_pos[0x10];
    s32 target;
    u8 pad144[0x270 - 0x144];
    s32 timer;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 aim_error;
} P_003D2E60;

typedef struct {
    u8 pad0[0x18];
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x60 - 0x21];
    u8 anim_flags;
    u8 pad61[0x68 - 0x61];
    P_003D2E60 *pvars;
} O_003D2E60;

extern G_003D1BE8 D_001A4BE0_003D2E60;
extern s32 D_L12_001DEEE0;
extern s32 D_L12_001DEEE8;
extern s32 D_L12_001DEEEC;
extern f32 D_L12_001DEEF8;
extern f32 D_L12_001DEF04;
extern f32 D_L12_001DEF08;
extern f32 D_L12_001DEF10;
extern s32 D_L12_001DEF1C;
extern s32 D_L12_001DEF20;
extern s32 D_L12_001DEF24;
extern s32 D_L12_001DEF28;
__asm__(".extern D_L12_001DEEE0, 4");
__asm__(".extern D_L12_001DEEE8, 4");
__asm__(".extern D_L12_001DEEEC, 4");
__asm__(".extern D_L12_001DEEF8, 4");
__asm__(".extern D_L12_001DEF04, 4");
__asm__(".extern D_L12_001DEF08, 4");
__asm__(".extern D_L12_001DEF10, 4");
__asm__(".extern D_L12_001DEF1C, 4");
__asm__(".extern D_L12_001DEF20, 4");
__asm__(".extern D_L12_001DEF24, 4");
__asm__(".extern D_L12_001DEF28, 4");
extern s32 func_L12_003D3338(u8 *, u8 *);
extern s32 func_L12_003D3488(u8 *, u8 *);
extern void func_L12_003D36B0(u8 *, s32);
extern s32 func_L12_003D3748(s32, u8 *, s32);
extern void func_L12_003D37F0(u8 *, P_003D1BE8 *);
extern void func_L12_003D3978(u8 *, u8 *);
extern void func_L12_003D3A80(u8 *, u8 *);
extern s32 func_L01_004561B8(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_L01_00443A18(f32, f32);

/* Per-frame update of a turret: waits for a target (state 1), opens (2), scans in random
   directions (4), tracks and counts down (5) and fires (6). Its fire delays differ when the
   target is the hero riding the class 0x1A17 vehicle. */
void func_L12_003D2E60(O_003D2E60 *moby) {
    P_003D2E60 *pvars;
    f32 point[4];

    pvars = moby->pvars;
    if (moby->state == 0 && func_L12_003D3338((u8 *)moby, (u8 *)pvars) == 0) {
        return;
    }
    if (func_L12_003D3488((u8 *)moby, (u8 *)pvars) == 0) {
        func_L12_003D36B0((u8 *)moby, 1);
        return;
    }
    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_003C2F58(moby, 2, point);
            pvars->height = point[2] - moby->z;
            pvars->timer = 0;
        }
        if (func_L12_003D3748((s32)moby, (u8 *)pvars, 0) != 0) {
            if (pvars->timer != 0) {
                if (func_0038CAD0(&pvars->timer) != 0) {
                    func_003C3A10(moby, 1, 0, 8);
                    func_L01_004450F0(moby, 2, -1);
                }
            } else {
                pvars->timer = D_L12_001DEEE0;
            }
        }
        break;
    case 2:
        func_003C2F58(moby, 2, point);
        pvars->height = point[2] - moby->z;
        if ((moby->anim_flags & 2) != 0) {
            func_003C3A10(moby, 2, 0, 8);
            if (func_L12_003D3748((s32)moby, (u8 *)pvars, 1) != 0) {
                pvars->timer = (pvars->target == D_001A4BE0_003D2E60.f25C0 && D_001A4BE0_003D2E60.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D2E60.f19E0 + 0xAA) == 0x1A17)
                              ? D_L12_001DEF24
                              : D_L12_001DEF1C;
                func_L01_004450F0(moby, 5, -1);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 3:
        func_003C2F58(moby, 2, point);
        pvars->height = point[2] - moby->z;
        if ((moby->anim_flags & 2) != 0) {
            func_003C3A10(moby, 0, 0, 8);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            pvars->aim_yaw = func_00382538();
            pvars->aim_pitch = func_003824E0(D_L12_001DEF04 * 0.017453292f, D_L12_001DEF08 * 0.017453292f);
            pvars->timer = func_00382498(D_L12_001DEEE8, D_L12_001DEEEC);
        }
        if (func_0038CAD0(&pvars->timer) != 0) {
            if (func_L12_003D3748((s32)moby, (u8 *)pvars, 1) != 0) {
                pvars->timer = D_L12_001DEF1C;
                func_L01_004450F0(moby, 5, -1);
            } else if (func_L12_003D3748((s32)moby, (u8 *)pvars, 0) != 0) {
                pvars->aim_yaw = func_00382538();
                pvars->aim_pitch = func_003824E0(D_L12_001DEF04 * 0.017453292f, D_L12_001DEF08 * 0.017453292f);
                pvars->timer = func_00382498(D_L12_001DEEE8, D_L12_001DEEEC);
            } else {
                func_003C3A10(moby, 4, 0, 8);
                func_L01_004450F0(moby, 3, -1);
            }
        } else if (D_001A4BE0_003D2E60.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D2E60.f19E0 + 0xAA) == 0x1A17 && func_L12_003D3748((s32)moby, (u8 *)pvars, 1) != 0) {
            pvars->timer = (pvars->target == D_001A4BE0_003D2E60.f25C0) ? D_L12_001DEF24 : D_L12_001DEF1C;
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            if (func_L01_0040E570((u8 *)moby + 0x10, pvars->target_pos) < D_L12_001DEF10 * D_L12_001DEF10) {
                pvars->aim_error = func_L01_00443A18(D_L12_001DEEF8 * 0.75f * 0.017453292f, D_L12_001DEEF8 * 0.017453292f);
            } else {
                pvars->aim_error = 0.0f;
            }
        }
        if (func_0038CAD0(&pvars->timer) != 0) {
            if (func_L12_003D3748((s32)moby, (u8 *)pvars, 1) != 0) {
                func_L01_004450F0(moby, 6, -1);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        } else if (func_L12_003D3748((s32)moby, (u8 *)pvars, 1) != 0) {
            func_L12_003D3978((u8 *)moby, (u8 *)pvars);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(moby, 3, 0, 1);
            func_L12_003D3A80((u8 *)moby, (u8 *)pvars);
        }
        if ((moby->anim_flags & 2) != 0) {
            if (pvars->target == D_001A4BE0_003D2E60.f25C0 && D_001A4BE0_003D2E60.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D2E60.f19E0 + 0xAA) == 0x1A17) {
                pvars->timer = D_L12_001DEF28;
            } else {
                pvars->timer = D_L12_001DEF20;
            }
            func_003C3A10(moby, 2, 0, 1);
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    }
    func_L12_003D37F0((u8 *)moby, (P_003D1BE8 *)pvars);
}
/* localdecomp:end func_L12_003D2E60 */

/* localdecomp:start func_L12_003D3338 */
extern u8 D_L12_001DEF14;
__asm__(".extern D_L12_001DEF14, 4");
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern Vt003D1AA8 *func_L01_0043B548(s32 a0, s32 a1);
extern void func_003C3938(void *a0, s32 a1, s32 a2);

/* Initializes the turret's pvars. If pvars +0x150 is positive the moby is handed to class
   0x19E1's handler and 0 is returned; otherwise it enters state 1 and returns 1. */
s32 func_L12_003D3338(u8 *moby, u8 *pvars) {
    Vt003D1AA8 *handler;
    s16 health;
    u8 *moby_class = *(u8 **)(moby + 0x24);

    *(f32 *)(moby + 0x2C) = *(f32 *)(moby_class + 0x24) + *(f32 *)(moby_class + 0x24);
    *(f32 *)(pvars + 0xC8) = 2.0f;
    pvars[0xB8] = 0xFF;
    *(f32 *)(pvars + 0xCC) = 2.0f;
    pvars[0x81] = 0xFF;
    health = *(s16 *)(pvars + 0x34);
    pvars[0xE7] = 1;
    if (health == 0) {
        *(s16 *)(pvars + 0x34) = 30;
        *(f32 *)(pvars + 0x30) = 30.0f;
    }
    *(f32 *)(pvars + 0x40) = 0.6f;
    pvars[0x38] = 2;
    pvars[0x64] = 1;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    if (pvars[0x44] == 0) {
        pvars[0x44] = D_L12_001DEF14;
    }
    *(f32 *)(pvars + 0x274) = *(f32 *)(moby + 0xF8);
    *(s32 *)(pvars + 0x278) = 0;
    func_0038CB78(pvars + 0x160, 0, 0x80);
    func_0038CB78(pvars + 0x1E0, 0, 0x80);
    if (*(s32 *)(pvars + 0x150) > 0) {
        handler = func_L01_0043B548(6625, 108);
        *(s32 *)(pvars + 0x150) = -1;
        func_003C3938(moby, 0, 0);
        pvars[0x15E] = 7;
        handler->f0(moby);
        return 0;
    }
    func_L01_004450F0(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D3338 */

/* localdecomp:start func_L12_003D3488 */
extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
extern void func_L12_003D3538(u8 *, u8 *, s32);
extern void func_L01_00456BD0(u8 *, s32);

/* Handles hits on the turret. Destroys it and returns 0 when a hit kills it or pvars +0x5E or
   +0x3E ask for removal; otherwise registers it as an enemy and returns 1. */
s32 func_L12_003D3488(u8 *moby, u8 *pvars) {
    s32 reaction = func_L01_00452FB0(moby, pvars + 112, 0, 0, 0);

    if (reaction != 0) {
        if ((u32)(reaction - 4) < 2) {
            func_L12_003D3538(moby, pvars, 1);
            return 0;
        }
    }
    if (pvars[94] != 0) {
        func_L12_003D3538(moby, pvars, 1);
        return 0;
    }
    if (pvars[62] == 2) {
        func_L12_003D3538(moby, pvars, 0);
        return 0;
    }
    func_L01_00456BD0(moby, 3);
    return 1;
}
/* localdecomp:end func_L12_003D3488 */
