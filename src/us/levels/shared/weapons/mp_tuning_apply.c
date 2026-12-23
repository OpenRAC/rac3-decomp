#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006729B0 (src/levels/shared/L39_00672828.c) */
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L39_00670060 */
typedef struct MpWeaponTuning {
    s16 h0[25];
    u8 pad32[2];
    f32 f34[25];
    u8 pad98[0x160 - 0x98];
    f32 f160[25];
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    f32 f1D4;
    s32 w1D8;
} MpWeaponTuning;

typedef struct MpWeaponStatRow {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20[4];
    f32 f24;
    f32 f28;
    u8 pad2C[4];
    f32 f30[2];
    u8 pad38[0x80 - 0x38];
} MpWeaponStatRow;

extern MpWeaponTuning mp_weapon_tuning_us;
extern MpWeaponStatRow D_L39_0049C950_00670060[];
extern f32 D_001A6FA8[] __attribute__((section(".sdata")));
extern f32 D_001A700C[] __attribute__((section(".sdata")));
extern f32 D_L39_0024ACE4_00670060;
extern f32 D_L39_0024ACEC_00670060;
extern f32 D_L39_0024AFE8_00670060;
extern f32 hover_vehicle_bomb_damage_us;
extern f32 D_L39_0024ABF0_00670060;

extern s32 mp_tuning_checksum_us(void);
extern void weapon_override_int(s32, s16 *, s16);
extern void weapon_override_float(s32, f32, f32 *);
extern void tuning_override_float(f32 *, s32, f32);

void mp_tuning_apply_us(void) {
    s32 i;

    if (mp_tuning_checksum_us() == mp_weapon_tuning_us.w1D8) {
        for (i = 0; i < 25; i++) {
            if (mp_weapon_tuning_us.h0[i] > 0) {
                weapon_override_int(i, &D_L39_0049C950_00670060[i].h1E, mp_weapon_tuning_us.h0[i]);
            }
            if (mp_weapon_tuning_us.f34[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning_us.f34[i], &D_L39_0049C950_00670060[i].f24);
            }
            if (D_001A6FA8[i] > 0.0f) {
                weapon_override_float(i, D_001A6FA8[i], &D_L39_0049C950_00670060[i].f28);
            }
            if (D_001A700C[i] > 0.0f) {
                weapon_override_float(i, D_001A700C[i], &D_L39_0049C950_00670060[i].f30[0]);
            }
            if (mp_weapon_tuning_us.f160[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning_us.f160[i], &D_L39_0049C950_00670060[i].f30[1]);
            }
        }
        if (mp_weapon_tuning_us.f1C4 > 0.0f) {
            tuning_override_float(&D_L39_0024ACE4_00670060, 0x107C, mp_weapon_tuning_us.f1C4);
        }
        if (mp_weapon_tuning_us.f1C8 > 0.0f) {
            tuning_override_float(&D_L39_0024ACEC_00670060, 0x107C, mp_weapon_tuning_us.f1C8);
        }
        if (mp_weapon_tuning_us.f1CC > 0.0f) {
            tuning_override_float(&D_L39_0024AFE8_00670060, 0x107E, mp_weapon_tuning_us.f1CC);
        }
        if (mp_weapon_tuning_us.f1D0 > 0.0f) {
            tuning_override_float(&hover_vehicle_bomb_damage_us, 0x107E, mp_weapon_tuning_us.f1D0);
        }
        if (mp_weapon_tuning_us.f1D4 > 0.0f) {
            tuning_override_float(&D_L39_0024ABF0_00670060, 0x10C2, mp_weapon_tuning_us.f1D4);
        }
    }
}
/* localdecomp:end func_L39_00670060 */
