#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L04_003E20D0 */
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L04_003E2550(s32, u8 *, s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L04_003E26C8(void *, u8 *);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L04_003E2818(void *, u8 *);
extern void func_L04_003E25F8(void *, u8 *);
extern void func_L01_004450F0(void *, s32, s32);
__asm__(".extern D_L04_001DF030, 4");
__asm__(".extern D_L04_001DF034, 4");
__asm__(".extern D_L04_001DF038, 4");
__asm__(".extern D_L04_001DF03C, 4");
__asm__(".extern D_L04_001DF044, 4");
__asm__(".extern D_L04_001DF048, 4");
__asm__(".extern D_L04_001DF05C, 4");
__asm__(".extern D_L04_001DF060, 4");
extern s32 D_L04_001DF030;
extern s32 D_L04_001DF034;
extern s32 D_L04_001DF038;
extern s32 D_L04_001DF03C;
extern s32 D_L04_001DF044;
extern s32 D_L04_001DF048;
extern f32 D_L04_001DF05C;
extern f32 D_L04_001DF060;

typedef struct {
    u8 pad_0[0x60];
    s32 timer;              /* 0x60 */
    f32 aim_yaw;            /* 0x64 */
    f32 aim_pitch;          /* 0x68 */
} V_003E20D0;

typedef struct {
    u8 pad_0[0x20];
    u8 state;               /* 0x20 */
    u8 pad_21[0x43 - 0x21];
    u8 cur_seq;             /* 0x43 */
    u8 pad_44[0x48 - 0x44];
    f32 anim_speed;         /* 0x48 */
    u8 pad_4C[0x60 - 0x4C];
    u8 anim_flags;          /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    V_003E20D0 *pvar;       /* 0x68 */
    u8 pad_6C[0x78 - 0x6C];
    s32 color;              /* 0x78 */
} M_003E20D0;

/* Update for a small automatic turret: it idles (state 2), spins up (3), sweeps to random yaws
   while searching (4) and, with a target (6), aims at it and fires when the animation reaches
   its middle. */
void func_L04_003E20D0(M_003E20D0 *moby) {
    V_003E20D0 *pvars = moby->pvar;
    f32 spin_fraction;

    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (func_L01_004561B8(moby))
            pvars->timer = D_L04_001DF038;
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L04_001DF03C;
            func_003C3A10(moby, 1, 0, 0);
            moby->anim_speed = 0.25f;
        }
        if (moby->cur_seq == 1 && (moby->anim_flags & 2))
            func_003C3A10(moby, 2, 0, 0);
        if (func_0038CAD0(&pvars->timer) && moby->cur_seq != 1) {
            moby->color = D_L04_001DF034;
            pvars->aim_pitch = D_L04_001DF060 * 0.017453292f;
            func_L01_004450F0(moby, 4, -1);
        } else {
            spin_fraction = 1.0f - (f32)pvars->timer / (f32)D_L04_001DF03C;
            moby->color = func_0038DBD8(D_L04_001DF030, D_L04_001DF034, spin_fraction);
            pvars->aim_pitch = spin_fraction * (D_L04_001DF060 * 0.017453292f);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_003C3A10(moby, 2, 0, 5);
            pvars->timer = D_L04_001DF044;
        }
        if (func_L04_003E2550((s32)moby, (u8 *)pvars, 0)) {
            func_L01_004450F0(moby, 6, -1);
        } else if (func_0038CAD0(&pvars->timer)) {
            pvars->aim_yaw = func_00382538();
            pvars->aim_pitch = func_003824E0(D_L04_001DF05C * 0.017453292f, D_L04_001DF060 * 0.017453292f);
            pvars->timer = func_00382498(D_L04_001DF044, D_L04_001DF048);
        }
        break;
    case 5:
        break;
    case 6:
        if (func_L01_004561B8(moby))
            func_003C3A10(moby, 3, 5, 5);
        if (!func_L04_003E2550((s32)moby, (u8 *)pvars, 1)) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            func_L04_003E26C8(moby, (u8 *)pvars);
            if (func_L01_0044E1B8(moby, 0.5f))
                func_L04_003E2818(moby, (u8 *)pvars);
        }
        break;
    }
    func_L04_003E25F8(moby, (u8 *)pvars);
}
/* localdecomp:end func_L04_003E20D0 */

/* localdecomp:start func_L04_003E2390 */
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
__asm__(".extern D_L04_001DF040, 4");
__asm__(".extern D_L04_001DF030, 4");
__asm__(".extern D_L04_001DF064, 4");
extern f32 D_L04_001DF040;
extern s32 D_L04_001DF030;
extern f32 D_L04_001DF064;
/* Spawns the automatic turret (class 0x1B29) at a position and rotation and stores its search
   and attack settings. Returns the moby, or 0 if none could be spawned. */
u8 *func_L04_003E2390(s32 owner, u128_t *pos, u128_t *rot, s32 search_arg, s32 attack_arg, f32 search_range, f32 attack_range, f32 shot_value) {
    u8 *moby;
    u8 *pvars;
    u8 *moby_rot;
    moby = func_003C24B0(0x1B29, 0x200);
    if (moby != 0) {
        *(s32 *)(moby + 0xB8) = owner;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 2.0f;
        *(u16 *)(moby + 0x34) |= 0x20;
        pvars = *(u8 **)(moby + 0x68);
        *(u8 **)(pvars + 0xC) = pvars + 0x30;
        func_0038CB78(pvars + 0x30, 0, 0x20);
        *(u128_t *)(moby + 0x10) = *pos;
        moby_rot = moby + 0xF0;
        *(u128_t *)moby_rot = *rot;
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), D_L04_001DF040 * 0.017453292f);
        func_0038D308(moby + 0xC0, moby_rot);
        *(s32 *)(moby + 0x78) = D_L04_001DF030;
        *(s32 *)(pvars + 0x50) = search_arg;
        *(f32 *)(pvars + 0x54) = search_range;
        *(s32 *)(pvars + 0x58) = attack_arg;
        *(f32 *)(pvars + 0x5C) = attack_range;
        *(f32 *)(pvars + 0x64) = *(f32 *)(moby + 0xF8);
        *(s32 *)(pvars + 0x68) = 0;
        if (shot_value != *(f32 *)(pvars + 0x68))
            *(f32 *)(pvars + 0x6C) = shot_value;
        else
            *(f32 *)(pvars + 0x6C) = D_L04_001DF064;
        func_0038CB78(pvars + 0x70, 0, 0x80);
        func_0038CB78(pvars + 0xF0, 0, 0x80);
        func_0038CB78(pvars + 0x170, 0, 0x80);
        func_L01_004450F0(moby, 1, -1);
    }
    return moby;
}
/* localdecomp:end func_L04_003E2390 */
