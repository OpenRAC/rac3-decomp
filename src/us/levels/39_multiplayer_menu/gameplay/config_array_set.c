#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_0066FB20 */
extern struct MpWeaponTuning mp_weapon_tuning_us;
extern char config_index_separator_us[];
extern char config_key_ma_us[];
extern char config_key_mps_us[];
extern char config_key_sps_us[];
extern char config_key_gd1_us[];
extern char config_key_gd2_us[];
extern char config_key_bdd_us[];
extern char config_key_bpd_us[];
extern char config_key_fdd_us[];
extern char config_key_fpd_us[];
extern char D_L39_00246600_0066FB20[];
extern char *mp_strstr_us(char *, char *);
extern s32 mp_atoi_us(char *);
extern s32 mp_strncmp_us(char *, char *, s32);
extern s32 mp_atof_us(char *);
extern f32 func_00131ED8(s32);
extern s32 mp_strcmp_us(char *, char *);

/* Parses one key and value string of a config: keys with a numeric suffix below 26 store an int or
 * float into one of five arrays of `mp_weapon_tuning_us`, and plain keys store a float into f[0] to f[4].
 * Returns 1 when the key was recognised, else 0. */
s32 config_array_set_us(char *key, char *val) {
    s32 ret = 0;
    char *p;
    u32 i;
    f32 v;

    p = mp_strstr_us(key, config_index_separator_us);
    if (p != 0) {
        i = mp_atoi_us(p + 1);
        if (i < 26) {
            if (mp_strncmp_us(key, config_key_ma_us, 2) == 0) {
                ret = 1;
                mp_weapon_tuning_us.ints[i] = mp_atoi_us(val);
            } else if (mp_strncmp_us(key, config_key_mps_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.floats_b[i] = func_00131ED8(mp_atof_us(val));
            } else if (mp_strncmp_us(key, config_key_sps_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.floats_c[i] = func_00131ED8(mp_atof_us(val));
            } else if (mp_strncmp_us(key, config_key_gd1_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.floats_d[i] = func_00131ED8(mp_atof_us(val));
            } else if (mp_strncmp_us(key, config_key_gd2_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.floats_e[i] = func_00131ED8(mp_atof_us(val));
            }
        }
    } else {
        v = func_00131ED8(mp_atof_us(val));
        if (mp_strcmp_us(key, config_key_bdd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.unk_1C4 = v;
        } else if (mp_strcmp_us(key, config_key_bpd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.unk_1C8 = v;
        } else if (mp_strcmp_us(key, config_key_fdd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.unk_1CC = v;
        } else if (mp_strcmp_us(key, config_key_fpd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.unk_1D0 = v;
        } else if (mp_strcmp_us(key, D_L39_00246600_0066FB20) == 0) {
            ret = 1;
            mp_weapon_tuning_us.unk_1D4 = v;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_0066FB20 */
