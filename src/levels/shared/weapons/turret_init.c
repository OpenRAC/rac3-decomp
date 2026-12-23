#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_init.h"

/* declared by functions of L04_003D0968.c, which this file was cut from */
typedef void (*Fn_003CF2A0)(u8 *);
extern Fn_003CF2A0 *class_vtable_get_kind0(s32, s32);

/* localdecomp:start func_L04_003D3018 */
typedef void (*Fn_003D3018)(u8 *);

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x44 - 0x36];
    u8 b44;
    u8 pad45[0x70 - 0x45];
    s32 w70;
    u8 pad74[0x7E - 0x74];
    u8 b7E;
    u8 pad7F;
    u8 b80;
    u8 pad81[0x84 - 0x81];
    s32 w84;
    s32 w88;
    f32 f8C;
    s32 w90;
    s32 w94;
    s32 w98;
    f32 f9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    u8 padAC[0xB8 - 0xAC];
    f32 fB8;
    u8 padBC[0xC8 - 0xBC];
    s32 wC8;
    u8 padCC[0xD0 - 0xCC];
    s32 wD0;
    s32 wD4;
} TurretVars;

extern u8 *D_001A30F4 __attribute__((section(".data")));
extern s32 level_current;
__asm__(".extern D_001D545C_003D3018, 16");
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_damage_scale_alt;
__asm__(".extern D_L04_001DA8B8, 4");
extern f32 challenge_health_scale_alt;
__asm__(".extern D_L04_001DA8B0, 4");
extern f32 challenge_damage_scales[];
extern f32 challenge_health_scales[];
extern f32 rand_angle(void);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);

/* Sets up a mountable object (probably a turret): default health 50 and a byte at +0x44 of 9,
   both scaled in challenge mode, then picks its starting state. If pvar +0x70 is positive, hands
   over to class 0x19E1's handler instead. */
void turret_init(u8 *moby, TurretVars *pvars) {
    s32 scaled_value;

    moby[0xBC] = 0;
    pvars->fB8 = *(f32 *)(moby + 0x18);
    pvars->wC8 = -1;
    pvars->f8C = 1.0f;
    pvars->wA0 = 0;
    pvars->w94 = 0;
    pvars->w98 = 0;
    pvars->wA4 = 0;
    pvars->wA8 = 0;
    pvars->w88 = 0;
    pvars->wD4 = 0;
    D_001A30F4 = moby;
    pvars->f9C = rand_angle();
    if (pvars->h34 == 0) {
        pvars->h34 = 50;
        if (challenge_mode_active() != 0) {
            pvars->h34 = pvars->h34 * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
        }
    }
    pvars->f30 = pvars->h34;
    if (pvars->b44 == 0) {
        pvars->b44 = 9;
        if (challenge_mode_active() != 0) {
            scaled_value = pvars->b44 * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]);
            if (scaled_value > 255) {
                scaled_value = 255;
            }
            pvars->b44 = scaled_value;
        }
    }
    pvars->w84 = 0;
    pvars->w90 = 0;
    moby_set_state(moby, 1, -1);
    moby_set_triggered(moby, 0);
    if (pvars->w70 > 0) {
        Fn_003CF2A0 *handlers = class_vtable_get_kind0(6625, 108);
        pvars->w70 = -1;
        pvars->b7E = 4;
        (*handlers)(moby);
    } else if (pvars->b80 != 0) {
        moby_set_state(moby, 5, -1);
    } else if (pvars->wD0 != -1) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L04_003D3018 */
