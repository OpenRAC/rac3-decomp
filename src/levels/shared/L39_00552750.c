#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_00552750 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern f32 func_L39_005B44C8(void);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_005FF198(u8 *, u8 *, u8 *);

/* Spawns a deployable (class 0x10A9) for a hero at a position with a velocity, oriented like the
   hero's body and starting almost flat; a nonzero flag starts it already landed (state 1).
   Records the local up direction used as gravity. Returns the moby or 0. */
u8 *func_L39_00552750(s32 source_moby, u8 *hero, u8 *start, u8 *velocity, s32 landed, f32 a5) {
    u8 *moby = func_003C24B0(0x10A9, 0x80);
    u8 *pvars;
    u8 stamp;
    u8 *pos;
    u8 *up_row;
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        stamp = 0xFF;
        *(u16 *)(moby + 0x32) = stamp;
        moby[0x30] = stamp;
        if (landed != 0) {
            moby[0x20] = 1;
        } else {
            moby[0x20] = 0;
        }
        up_row = moby + 0xE0;
        pos = moby + 0x10;
        *(u128_t *)pos = *(u128_t *)start;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(f32 *)(pvars + 0x10) = func_L39_005B44C8();
        *(f32 *)(pvars + 0x18) = 0.005f;
        *(f32 *)(pvars + 0x1C) = 0.01f;
        *(s32 *)(pvars + 0x24) = -1;
        *(f32 *)(pvars + 0x28) = a5;
        *(s32 *)(pvars + 0x30) = 0x19;
        *(s32 *)(pvars + 0x14) = 0;
        *(u8 **)(pvars + 0x2C) = hero;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 3.25f;
        moby[0x23] = 0x14;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(s32 *)(moby + 0xB8) = source_moby;
        *(u128_t *)(moby + 0xC0) = *(u128_t *)(*(u8 **)(hero + 0x2524) + 0xC0);
        *(u128_t *)(moby + 0xD0) = *(u128_t *)(*(u8 **)(hero + 0x2524) + 0xD0);
        *(u128_t *)(moby + 0xE0) = *(u128_t *)(*(u8 **)(hero + 0x2524) + 0xE0);
        func_0038CF68(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        func_0038CF68(up_row, up_row, *(f32 *)(pvars + 0x1C));
        *(u16 *)(moby + 0x34) |= 4;
        *(s32 *)(moby + 0x98) = 0;
        pvars[0x70] = hero != 0 && *(s16 *)(hero + 0x2D8) != 0;
        func_L39_005FF198(hero, pos, pvars + 0x60);
        func_0038CF68(pvars + 0x60, pvars + 0x60, 0.0048f);
    }
    return moby;
}
/* localdecomp:end func_L39_00552750 */

/* localdecomp:start func_L39_00552920 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00552920;
typedef struct { u8 b[0x30]; } __attribute__((aligned(16))) B_00552920;

extern u8 D_001FE020[];
extern u8 D_L39_0025F760[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_0038CAD0(void *);
extern u8 func_L39_005FF0B8(void *, void *, void *, s32, f32);
extern f32 func_L39_00632678(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L39_00554888(u8 *);
extern void func_L39_00553148(u8 *);
extern void func_L39_005537B8(u8 *);
extern void func_L39_00553C30(u8 *);
extern void func_L39_00554A70(void *, void *, void *);
extern s32 func_L39_00554DD8(s32);
extern void func_L39_00554D98(void *, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern s32 func_L39_005F2FA0(void *, s32);
extern void func_L01_00424D88(s32);
extern void func_L39_005F3088(s32);
extern void func_L39_00554E18(void *, s32);
extern void func_003C7C38(void *);
extern void func_003C2880(void *);

/* Update of the class 0x10A9 deployable. It flies under gravity until it hits something (state
   0), joins its owner's list (1), grows to full size (2), then stays for a limited time (3 and
   4) before fading out and being removed (5); leaving the world removes it at once. Finally
   updates the moby's bounds at its current size. */
void func_L39_00552920(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hero = *(u8 **)(pvars + 0x2C);
    V_00552920 prev;
    V_00552920 step;
    V_00552920 point;
    V_00552920 other;
    B_00552920 damage;
    f32 base_scale;
    s32 landed_on;
    s32 cnt;
    s32 sound_slot;
    u8 *sound;
    u8 *o2;

    switch (moby[0x20]) {
    case 0:
        prev = *(V_00552920 *)(moby + 0x10);
        func_0038CF68(&step, pvars + 0x60, 0.2f);
        vec_add_ab(&step, &step, moby + 0x10);
        pvars[0x70] = func_L39_005FF0B8(pvars + 0x60, &step, pvars, pvars[0x70], 0.0048f);
        vec_add_ab(moby + 0x10, pvars, moby + 0x10);
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            goto cleanup;
        }
        landed_on = 0;
        if (++*(s32 *)(pvars + 0x14) >= 0x1A) {
            vec_sub_ab(&point, moby + 0x10, hero + 0xA0);
            if (func_L39_00632678(hero, &point) < 0.5f) {
                func_0038CF68(&point, hero + 0x40, -3.0f);
                vec_add_ab(&point, &point, &prev);
                if (func_003D3CB0(&prev, &point, 2, 0, 0) == 0) {
                    landed_on = -1;
                }
            }
        }
        if (landed_on == 0) {
            *(s32 *)(*(u8 **)(hero + 0x2524) + 0x98) = 0;
            landed_on = func_003D3CB0(&prev, moby + 0x10, 0x10, *(s32 *)(moby + 0xB8), 0);
            o2 = *(u8 **)(hero + 0x2524);
            *(s32 *)(o2 + 0x98) = *(s32 *)(*(u8 **)(o2 + 0x24) + 0x10);
            if (landed_on == 0) {
                goto state0_check;
            }
        }
        if (landed_on != -1) {
            *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)D_L39_0025F760;
            *(vu0_v4 *)(pvars + 0x50) = *(vu0_v4 *)D_L39_0025F760;
        } else {
            *(V_00552920 *)(moby + 0x10) = prev;
            *(V_00552920 *)(pvars + 0x50) = prev;
        }
        func_0038CF68(&point, pvars + 0x60, 0.1f);
        vec_add_ab(moby + 0x10, moby + 0x10, &point);
        *(s32 *)(pvars + 0x14) = 0;
        func_L01_004450F0(moby, 1, -1);
        func_0038CF68(moby + 0xE0, pvars + 0x60, 1.0f);
        *(V_00552920 *)(moby + 0xC0) = *(V_00552920 *)(*(u8 **)(hero + 0x2524) + 0xC0);
        func_0038CE90(moby + 0xD0, moby + 0xC0, moby + 0xE0);
        func_0038CE90(moby + 0xC0, moby + 0xE0, moby + 0xD0);
        func_0038CF68(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        func_0038CF68(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1C));
        other = *(V_00552920 *)pvars;
        func_0038CE20(&other, &other, 3.0f);
        other.w = 5627.925f;
        func_L01_00446760(&damage, moby, 0x10000, 5.0f, &other);
        damage.b[0x19] = 1;
        *(u16 *)(damage.b + 0x1A) = *(u16 *)(moby + 0xAA);
        damage.b[0x18] = 0;
        func_003D4D00(moby + 0x10, 0, 1.0f, moby, &damage);
    state0_check:
        point = *(V_00552920 *)(moby + 0x10);
        point.w = 2.0f;
        if (func_L39_005BE900(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_00404A10(func_L39_00554888, moby);
        other = *(V_00552920 *)(moby + 0x10);
        func_L39_00554A70(moby, &other, &prev);
        goto draw;
    case 1:
        if (func_L39_00554DD8(*(s32 *)(hero + 0x2544)) == 0) {
            func_L39_00554D98(moby, *(s32 *)(hero + 0x2544));
        }
        *(s32 *)(pvars + 0x44) = 0;
        *(s32 *)(pvars + 0x48) = 0;
        *(s32 *)(pvars + 0x4C) = 0;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x38) = 0;
        *(s32 *)(pvars + 0x3C) = 0;
        *(s32 *)(pvars + 0x40) = 0;
        func_L39_005F33E0(1, 0, moby);
        func_L01_004450F0(moby, 2, -1);
        goto draw;
    case 2:
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            goto cleanup;
        }
        if (*(f32 *)(pvars + 0x18) < 2.2f) {
            *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + 0.02f;
        }
        if (*(f32 *)(pvars + 0x1C) < 1.2f) {
            *(f32 *)(pvars + 0x1C) = *(f32 *)(pvars + 0x1C) + 0.02f;
        }
        if (2.2f <= *(f32 *)(pvars + 0x18)) {
            if (1.2f <= *(f32 *)(pvars + 0x1C)) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        func_0038CF68(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        func_0038CF68(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1C));
        func_0038CF68(&step, pvars + 0x60, 0.01f);
        vec_add_ab(moby + 0x10, moby + 0x10, &step);
        point = *(V_00552920 *)(moby + 0x10);
        point.w = 2.0f;
        if (func_L39_005BE900(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_00404A10(func_L39_00553148, moby);
        other = *(V_00552920 *)(moby + 0x10);
        func_L39_00554A70(moby, &other, &prev);
        goto draw;
    case 3:
        if (++*(s32 *)(pvars + 0x14) >= 0x5DD) {
            *(s32 *)(pvars + 0x14) = 0;
            func_L01_004450F0(moby, 5, -1);
        }
        if (func_L39_005F2FA0(moby, *(s32 *)(pvars + 0x20)) == 0) {
            *(s32 *)(pvars + 0x20) = func_L39_005F33E0(0, 4, moby);
        }
        step = *(V_00552920 *)(moby + 0x10);
        step.w = 2.0f;
        if (func_L39_005BE900(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_00404A10(func_L39_00553148, moby);
        goto draw;
    case 4:
        if (++*(s32 *)(pvars + 0x14) >= 0x342) {
            *(s32 *)(pvars + 0x14) = 0;
            func_L01_004450F0(moby, 5, -1);
        }
        if (func_0038CAD0(pvars + 0x30) != 0) {
            func_L01_004450F0(moby, 2, -1);
            *(s32 *)(pvars + 0x40) = 0;
            *(s32 *)(pvars + 0x30) = 0x19;
        }
        step = *(V_00552920 *)(moby + 0x10);
        step.w = 2.0f;
        if (func_L39_005BE900(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_00404A10(func_L39_005537B8, moby);
        goto draw;
    case 5:
        if (++*(s32 *)(pvars + 0x14) >= 0x12) {
        cleanup:
            if (*(s32 *)(pvars + 0x24) != -1) {
                func_L01_00424D88(*(s32 *)(pvars + 0x24));
            }
            *(s32 *)(pvars + 0x24) = -1;
            sound_slot = *(s32 *)(pvars + 0x20);
            if (sound_slot != -1) {
                sound = D_001FE020 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x20) = -1;
            func_L39_00554E18(moby, *(s32 *)(hero + 0x2544));
            func_003C2880(moby);
            return;
        }
        func_L01_00404A10(func_L39_00553C30, moby);
        goto draw;
    default:
        goto draw;
    }
draw:
    base_scale = *(f32 *)(moby + 0x2C);
    *(f32 *)(moby + 0x2C) = *(f32 *)(pvars + 0x18) * base_scale;
    moby[0xA8] = 0xFF;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    func_003C7C38(moby);
    *(f32 *)(moby + 0x2C) = base_scale;
    *(s32 *)(moby + 0x98) = 0;
}
/* localdecomp:end func_L39_00552920 */

/* localdecomp:start func_L39_00553148 */
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern void func_L01_0037BCF8(void *, void *, s32, u32, f32, f32, f32, s32);
extern void func_L01_0037BE80(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern u8 D_L39_0024DE00[];
extern u32 D_L39_0024B188[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B1A8[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B1E8[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B208[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B228[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B248[] __attribute__((section(".sdata")));
extern u32 D_L39_0024B1C8[] __attribute__((section(".sdata")));
extern s32 D_L39_0024B158;
__asm__(".extern D_L39_0024B158, 4");
extern s32 D_L39_0024B15C;
__asm__(".extern D_L39_0024B15C, 4");
extern s32 D_L39_0024B160;
__asm__(".extern D_L39_0024B160, 4");
extern s32 D_L39_0024B164;
__asm__(".extern D_L39_0024B164, 4");
extern s32 D_L39_0024B168;
__asm__(".extern D_L39_0024B168, 4");
extern s32 D_L39_0024B16C;
__asm__(".extern D_L39_0024B16C, 4");
extern s32 D_L39_0024B170;
__asm__(".extern D_L39_0024B170, 4");
extern f32 D_L39_0024B174;
__asm__(".extern D_L39_0024B174, 4");
extern f32 D_L39_0024B178;
__asm__(".extern D_L39_0024B178, 4");
extern f32 D_L39_0024B17C;
__asm__(".extern D_L39_0024B17C, 4");
extern f32 D_L39_0024B180;
__asm__(".extern D_L39_0024B180, 4");

/* Draw callback of the grown deployable: spins its layers at random rates and draws them in the
   owner team's colors, fading some in or out with the flat distance to the point at
   D_L39_0024DE00. Each layer has its own on/off switch. */
void func_L39_00553148(u8 *moby) {
    u8 state;
    u8 *pvars;
    f32 *q;
    f32 *p;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(u8 **)(moby + 0x68);
            if (pvars != 0) {
                
                team = *(s32 *)(*(u8 **)(pvars + 0x2C) + 0x2548);
                *(f32 *)(pvars + 0x44) = func_0038DAB8(*(f32 *)(pvars + 0x44), func_L39_005B4410(-0.5f, -1.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x34) = func_0038DAB8(*(f32 *)(pvars + 0x34), func_L39_005B4410(-1.0f, -2.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_L39_005B4410(-1.0f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x38) = func_0038DAB8(*(f32 *)(pvars + 0x38), func_L39_005B4410(-1.5f, -2.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x4C) = func_0038DAB8(*(f32 *)(pvars + 0x4C), func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x3C) = func_0038DAB8(*(f32 *)(pvars + 0x3C), func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                distance = func_L01_0040E570(moby + 0x10, D_L39_0024DE00);
                r = distance < D_L39_0024B178 ? (distance - D_L39_0024B174) / (D_L39_0024B178 - D_L39_0024B174) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
                r = distance < D_L39_0024B180 ? (distance - D_L39_0024B17C) / (D_L39_0024B180 - D_L39_0024B17C) : 1.0f;
                far_fade = r < 0.0f ? 0.0f : r;
                if (D_L39_0024B158) {
                    func_003D9508(moby + 0x10, 0x39, D_L39_0024B188[team], 1, 0.1875f, 0.0f, *(f32 *)(pvars + 0x34));
                    func_003D9508(moby + 0x10, 0x39, D_L39_0024B188[team], 1, 0.1875f, 0.0f, -*(f32 *)(pvars + 0x3C));
                }
                if (D_L39_0024B15C) {
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, D_L39_0024B1A8[team], 0.22500001f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.25f && D_L39_0024B160) {
                    u32 color = D_L39_0024B1E8[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, color, 1.0f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.0f && D_L39_0024B164) {
                    u32 color = D_L39_0024B208[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BCF8(moby, moby + 0x10, 8, color, 1.1f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (D_L39_0024B168) {
                    f32 s = 1.0f - near_fade;
                    u32 color = D_L39_0024B228[team];
                    if (s * 3.0f + 1.0f != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * s * 3.0f + 1.0f);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x44), *(f32 *)(pvars + 0x34), 0.0f, 0);
                }
                if (near_fade > 0.2f && D_L39_0024B16C) {
                    u32 color = D_L39_0024B248[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), 0.02f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), -0.02f, 0);
                }
                if (D_L39_0024B170) {
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, D_L39_0024B1C8[team], 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), 0.04f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, D_L39_0024B1C8[team], 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00553148 */

/* localdecomp:start func_L39_005537B8 */
extern u32 D_L39_0024B1A8_005537B8[] __attribute__((section(".sdata")));
typedef struct S_005537B8 {
    u8 pad00[0x2C];
    u8 *p2C;
    u8 pad30[4];
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
} S_005537B8;

__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
/* Draw callback of the deployable in state 4: the same spinning team-colored layers with fixed
   colors for some, plus a ring that keeps growing up to 1.1. */
void func_L39_005537B8(u8 *moby) {
    u8 state;
    S_005537B8 *pvars;
    s32 team;
    f32 ring_size;
    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(S_005537B8 **)(moby + 0x68);
            if (pvars != 0) {
                team = *(s32 *)(pvars->p2C + 0x2548);
                pvars->f44 = func_0038DAB8(pvars->f44, func_L39_005B4410(-0.5f, -1.0f) * 0.017453292f);
                pvars->f34 = func_0038DAB8(pvars->f34, func_L39_005B4410(-1.0f, -2.0f) * 0.017453292f);
                pvars->f48 = func_0038DAB8(pvars->f48, func_L39_005B4410(-1.0f, -1.5f) * 0.017453292f);
                pvars->f38 = func_0038DAB8(pvars->f38, func_L39_005B4410(-1.5f, -2.5f) * 0.017453292f);
                pvars->f4C = func_0038DAB8(pvars->f4C, func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                pvars->f3C = func_0038DAB8(pvars->f3C, func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                if (D_L39_0024B158 != 0) {
                    func_003D9508(moby + 0x10, 0x39, D_L39_0024B188[team], 1, 0.2f, 0.0f, pvars->f34);
                    func_003D9508(moby + 0x10, 0x39, D_L39_0024B188[team], 1, 0.2f, 0.0f, -pvars->f3C);
                }
                if (D_L39_0024B15C != 0) {
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, D_L39_0024B1A8_005537B8[team], 0.22500001f, 0.01f, pvars->f38, 1);
                }
                if (D_L39_0024B160 != 0) {
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, 0x1510107F, 1.0f, 0.01f, pvars->f38, 1);
                }
                ring_size = pvars->f40;
                if (ring_size < 1.1f) {
                    u8 *p = moby + 0x10;
                    ring_size = ring_size + 0.05f;
                    pvars->f40 = ring_size;
                    if (D_L39_0024B164 != 0) {
                        func_L01_0037BCF8(moby, p, 8, 0x25204080, ring_size, 0.01f, pvars->f38, 1);
                    }
                    func_L01_0037BCF8(moby, p, 8, 0xF204080, 1.1f, 0.01f, pvars->f38, 1);
                }
                if (D_L39_0024B168 != 0) {
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, D_L39_0024B228[team], 1.0f, 1.0f, 1.0f, pvars->f44, pvars->f34, 0.0f, 0);
                }
                if (D_L39_0024B16C != 0) {
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->f48, pvars->f38, 0.02f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->f48, pvars->f38, -0.02f, 0);
                }
                if (D_L39_0024B170 != 0) {
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, D_L39_0024B1C8[team], 1.0f, 1.0f, 1.0f, pvars->f4C, pvars->f3C, 0.04f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, D_L39_0024B1C8[team], 1.0f, 1.0f, 1.0f, pvars->f4C, pvars->f3C, -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_005537B8 */

/* localdecomp:start func_L39_00553C30 */
__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
__asm__(".extern D_L39_0024B174, 4");
__asm__(".extern D_L39_0024B178, 4");
__asm__(".extern D_L39_0024B17C, 4");
__asm__(".extern D_L39_0024B180, 4");
/* Draw callback of the dying deployable: the same layers with alpha falling as its death timer
   runs, and the moby's own alpha fading too. */
void func_L39_00553C30(u8 *moby) {
    u8 state;
    u8 *pvars;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(u8 **)(moby + 0x68);
            if (pvars != 0) {
                team = *(s32 *)(*(u8 **)(pvars + 0x2C) + 0x2548);
                *(f32 *)(pvars + 0x44) = func_0038DAB8(*(f32 *)(pvars + 0x44), func_L39_005B4410(-0.5f, -1.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x34) = func_0038DAB8(*(f32 *)(pvars + 0x34), func_L39_005B4410(-1.0f, -2.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_L39_005B4410(-1.0f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x38) = func_0038DAB8(*(f32 *)(pvars + 0x38), func_L39_005B4410(-1.5f, -2.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x4C) = func_0038DAB8(*(f32 *)(pvars + 0x4C), func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x3C) = func_0038DAB8(*(f32 *)(pvars + 0x3C), func_L39_005B4410(-0.5f, -1.5f) * 0.017453292f);
                distance = func_L01_0040E570(moby + 0x10, D_L39_0024DE00);
                r = distance < D_L39_0024B178 ? (distance - D_L39_0024B174) / (D_L39_0024B178 - D_L39_0024B174) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
                r = distance < D_L39_0024B180 ? (distance - D_L39_0024B17C) / (D_L39_0024B180 - D_L39_0024B17C) : 1.0f;
                far_fade = r < 0.0f ? 0.0f : r;
                if (D_L39_0024B158) {
                    u32 color = D_L39_0024B188[team];
                    func_003D9508(moby + 0x10, 0x39, ((0x4F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, *(f32 *)(pvars + 0x34));
                    func_003D9508(moby + 0x10, 0x39, ((0x4F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, -*(f32 *)(pvars + 0x3C));
                }
                if (D_L39_0024B15C) {
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (D_L39_0024B1A8[team] & 0xFFFFFF), 0.22500001f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.25f && D_L39_0024B160) {
                    u32 color = D_L39_0024B1E8[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BCF8(moby, moby + 0x10, 0xB, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.0f && D_L39_0024B164) {
                    u32 color = D_L39_0024B208[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BCF8(moby, moby + 0x10, 8, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.1f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (D_L39_0024B168) {
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (D_L39_0024B228[team] & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x44), *(f32 *)(pvars + 0x34), 0.0f, 0);
                }
                if (near_fade > 0.2f && D_L39_0024B16C) {
                    u32 color = D_L39_0024B248[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), 0.02f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), -0.02f, 0);
                }
                if (D_L39_0024B170) {
                    u32 color = D_L39_0024B1C8[team];
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), 0.04f, 0);
                    func_L01_0037BE80(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), -0.04f, 0);
                }
                moby[0x23] = 0x15 - *(s32 *)(pvars + 0x14);
            }
        }
    }
}
/* localdecomp:end func_L39_00553C30 */
