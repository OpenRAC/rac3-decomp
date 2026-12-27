#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_00670060 */


extern struct MpWeaponTuning mp_weapon_tuning_us;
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

/* If the tuning block's checksum is correct, applies its overrides to the 25 weapon table entries
   and five global values. */
void mp_tuning_apply_us(void) {
    s32 i;

    if (mp_tuning_checksum_us() == mp_weapon_tuning_us.unk_1D8) {
        for (i = 0; i < 25; i++) {
            if (mp_weapon_tuning_us.ints[i] > 0) {
                weapon_override_int(i, &D_L39_0049C950_00670060[i].stat, mp_weapon_tuning_us.ints[i]);
            }
            if (mp_weapon_tuning_us.floats_b[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning_us.floats_b[i], &D_L39_0049C950_00670060[i].unk_24);
            }
            if (D_001A6FA8[i] > 0.0f) {
                weapon_override_float(i, D_001A6FA8[i], &D_L39_0049C950_00670060[i].unk_28);
            }
            if (D_001A700C[i] > 0.0f) {
                weapon_override_float(i, D_001A700C[i], &D_L39_0049C950_00670060[i].unk_30[0]);
            }
            if (mp_weapon_tuning_us.floats_e[i] > 0.0f) {
                weapon_override_float(i, mp_weapon_tuning_us.floats_e[i], &D_L39_0049C950_00670060[i].unk_30[1]);
            }
        }
        if (mp_weapon_tuning_us.unk_1C4 > 0.0f) {
            tuning_override_float(&D_L39_0024ACE4_00670060, 0x107C, mp_weapon_tuning_us.unk_1C4);
        }
        if (mp_weapon_tuning_us.unk_1C8 > 0.0f) {
            tuning_override_float(&D_L39_0024ACEC_00670060, 0x107C, mp_weapon_tuning_us.unk_1C8);
        }
        if (mp_weapon_tuning_us.unk_1CC > 0.0f) {
            tuning_override_float(&D_L39_0024AFE8_00670060, 0x107E, mp_weapon_tuning_us.unk_1CC);
        }
        if (mp_weapon_tuning_us.unk_1D0 > 0.0f) {
            tuning_override_float(&hover_vehicle_bomb_damage_us, 0x107E, mp_weapon_tuning_us.unk_1D0);
        }
        if (mp_weapon_tuning_us.unk_1D4 > 0.0f) {
            tuning_override_float(&D_L39_0024ABF0_00670060, 0x10C2, mp_weapon_tuning_us.unk_1D4);
        }
    }
}
/* localdecomp:end func_L39_00670060 */
