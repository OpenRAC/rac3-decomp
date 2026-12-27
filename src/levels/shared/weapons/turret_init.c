#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_init.h"
#include "structs/moby.h"

/* declared by functions of L04_003D0968.c, which this file was cut from */
typedef void (*Fn_003CF2A0)(u8 *);
extern Fn_003CF2A0 *class_vtable_get_kind0(s32, s32);

/* localdecomp:start func_L04_003D3018 */
typedef void (*Fn_003D3018)(u8 *);

typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[0x44 - 0x36];
    u8 unk_44;
    u8 pad45[0x70 - 0x45];
    s32 unk_70;
    u8 pad74[0x7E - 0x74];
    u8 unk_7E;
    u8 pad7F;
    u8 unk_80;
    u8 pad81[0x84 - 0x81];
    s32 unk_84;
    s32 unk_88;
    f32 unk_8C;
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
    f32 angle;
    s32 unk_A0;
    s32 unk_A4;
    s32 unk_A8;
    u8 padAC[0xB8 - 0xAC];
    f32 position_z;
    u8 padBC[0xC8 - 0xBC];
    s32 unk_C8;
    u8 padCC[0xD0 - 0xCC];
    s32 unk_D0;
    s32 unk_D4;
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

/*
 * Sets up a mountable object (probably a turret): default health 50 and a byte of 9, both scaled
 * in challenge mode, then picks its starting state. If pvar +0x70 is positive, hands over to class
 * 0x19E1's handler instead.
 */
void turret_init(struct Moby *moby, TurretVars *pvars) {
    s32 scaled_value;

    moby->class_byte = 0;
    pvars->position_z = moby->position.z;
    pvars->unk_C8 = -1;
    pvars->unk_8C = 1.0f;
    pvars->unk_A0 = 0;
    pvars->unk_94 = 0;
    pvars->unk_98 = 0;
    pvars->unk_A4 = 0;
    pvars->unk_A8 = 0;
    pvars->unk_88 = 0;
    pvars->unk_D4 = 0;
    D_001A30F4 = moby;
    pvars->angle = rand_angle();
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 50;
        if (challenge_mode_active() != 0) {
            pvars->unk_34 = pvars->unk_34 * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
        }
    }
    pvars->unk_30 = pvars->unk_34;
    if (pvars->unk_44 == 0) {
        pvars->unk_44 = 9;
        if (challenge_mode_active() != 0) {
            scaled_value = pvars->unk_44 * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]);
            if (scaled_value > 255) {
                scaled_value = 255;
            }
            pvars->unk_44 = scaled_value;
        }
    }
    pvars->unk_84 = 0;
    pvars->unk_90 = 0;
    moby_set_state(moby, 1, -1);
    moby_set_triggered(moby, 0);
    if (pvars->unk_70 > 0) {
        Fn_003CF2A0 *handlers = class_vtable_get_kind0(6625, 108);
        pvars->unk_70 = -1;
        pvars->unk_7E = 4;
        (*handlers)(moby);
    } else if (pvars->unk_80 != 0) {
        moby_set_state(moby, 5, -1);
    } else if (pvars->unk_D0 != -1) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L04_003D3018 */
