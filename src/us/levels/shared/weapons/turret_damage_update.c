#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003D3228 (src/levels/shared/L04_003D3228.c): 5 -> 6; 0.0432 -> 0.03; 0.432 -> 0.3; 15 -> 18 */
#include "vu0.h"

/* localdecomp:start func_L04_003D1350 */
typedef struct {
    u8 pad0[0x84];
    s32 w84;
    u8 pad88[8];
    s32 w90;
    u8 pad94[4];
    s32 w98;
    u8 pad9C[0x1C];
    f32 fB8;
    u8 padBC[0x18];
    s32 wD4;
    u8 padD8[0x18];
    u8 padF0[0x48];
    f32 f138;
    u8 pad13C[0x7C];
    f32 f1B8;
} TurretDamageVars;

typedef struct {
    u8 pad0[0x19E0];
    u8 *p19E0;
    u8 pad19E4[0xFFC];
} TurretDamageHeroView;

extern u8 *moby_array_base_marcadia_us;
__asm__(".extern D_L04_001DFE1C, 4");
extern f32 D_L04_001DEBC0_003D1350;
__asm__(".extern D_L04_001DEBC0_003D1350, 4");
extern f32 turret_gunner_damage_scale_us;
__asm__(".extern D_L04_001DEBF4, 4");
extern TurretDamageHeroView hero_us;
extern void moby_colour_pulse_update_us(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern s32 func_00388398(void *);
extern void hero_death_done_us(void);
extern void moby_set_triggered(void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void func_003BF4F8(void *, void *);
extern void turret_wreck_smoke(void *, void *);
extern void turret_destroy(void *, void *);

s32 turret_damage_update(u8 *o, u8 *s) {
    TurretDamageVars *st = (TurretDamageVars *)s;
    u8 *a;
    u8 *h;
    s32 b;
    s32 idx;
    f32 f;

    moby_colour_pulse_update_us(o, s + 0x1F0);
    if (o[0x20] == 5) {
        *(s32 *)(o + 0x78) = 0;
        b = o[0x43];
        if ((u32)(b - 1) < 2 || (u8)b == 5 || (u8)b == 4) {
            if (o[0x60] & 2) {
                func_003BE4F0(o, 0, 0, 6);
            }
        }
        if (st->wD4 != 0) {
            idx = *(s32 *)(*(u8 **)(st->wD4 + 0x68) + 0x50);
            if (idx == -1) {
                st->wD4 = 0;
            } else {
                a = moby_array_base_marcadia_us + (idx << 8);
                if (a == 0 || a[0x20] == 0xFE || a[0x20] == 0xFD) {
                    st->wD4 = 0;
                } else {
                    damage_queue_add_unpushed(a, o, 0x10001, o + 0x10, 9999.0f);
                }
            }
        }
        if (st->w90 != 0) {
            if (st->w98 != 0) {
                if (func_00388398(&st->w98) != 0) {
                    hero_death_done_us();
                    moby_set_triggered(o, 0);
                    st->w98 = 0;
                }
            }
        } else {
            st->f138 = st->f138 + 0.008726646f;
            f = st->f138;
            if (0.6981317f < st->f138) {
                st->f138 = 0.6981317f;
            }
            st->f1B8 = st->f138;
            joint_layer_drive(o, s + 0xF0, 2, 0.0299999993f, 0.300000012f);
            joint_layer_drive(o, s + 0x170, 3, 0.0299999993f, 0.300000012f);
        }
        *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + (st->fB8 - D_L04_001DEBC0_003D1350 - *(f32 *)(o + 0x18)) * 0.11f;
        turret_wreck_smoke(o, s);
        return 0;
    }
    h = damage_queue_get(o, 1, 0);
    if (h != 0) {
        if (func_00388398(s + 0x84) != 0) {
            if (o[0x20] == 3) {
                *(f32 *)(h + 0x2C) = *(f32 *)(h + 0x2C) * turret_gunner_damage_scale_us;
            }
            f = *(f32 *)(s + 0x30) - *(f32 *)(h + 0x2C);
            *(f32 *)(s + 0x30) = f;
            if (f < 0.0f) {
                *(f32 *)(s + 0x30) = 0.0f;
            }
            s[0x1F7] = 0xFF;
            func_003BF4F8(o, s + 0x1F0);
            if (hero_us.p19E0 == o) {
                *(s16 *)((u8 *)&hero_us + 0x21C) = 0x12;
            }
            st->w84 = 0x1E;
        }
        o[0xA8] = 0xFF;
        if (*(f32 *)(s + 0x30) == 0.0f) {
            turret_destroy(o, s);
            return 0;
        }
        return 1;
    }
    func_00388398(s + 0x84);
    return 1;
}
/* localdecomp:end func_L04_003D1350 */
