#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/config_array_set.h"

/* localdecomp:start func_L39_00672470 */
/*
 * config_array_set: A name/value command handler of the menu's command chain, like
 * `config_value_set`. If the name contains the separator string `config_index_separator`, the number after it
 * (below 26) is an index: names that begin with `config_key_ma` (2 chars) store the integer value in
 * `mp_weapon_tuning`.a[i]; those beginning with `config_key_mps`, `config_key_sps`, `config_key_gd1` or `config_key_gd2` (3
 * chars) store the converted float in b, c, d or e. Otherwise names equal to one of five
 * strings (`config_key_bdd` to `config_key_td`) store the float in `mp_weapon_tuning`.f[0..4]. Returns 1 when it
 * handled the command.
 */
typedef struct {
    s16 ints[26];
    f32 floats_b[25];
    f32 floats_c[25];
    f32 floats_d[25];
    f32 floats_e[25];
    f32 floats_f[5];
} ConfigArrays;
extern ConfigArrays mp_weapon_tuning;
extern char config_index_separator[];
extern char config_key_ma[];
extern char config_key_mps[];
extern char config_key_sps[];
extern char config_key_gd1[];
extern char config_key_gd2[];
extern char config_key_bdd[];
extern char config_key_bpd[];
extern char config_key_fdd[];
extern char config_key_fpd[];
extern char config_key_td[];
extern char *mp_strstr(char *, char *);
extern s32 mp_atoi(char *);
extern s32 mp_strncmp(char *, char *, s32);
extern s32 mp_atof(char *);
extern f32 func_131ED8(s32);
extern s32 mp_strcmp(char *, char *);

s32 config_array_set(char *key, char *value_text) {
    s32 handled = 0;
    char *sep;
    u32 index;
    f32 number;

    sep = mp_strstr(key, config_index_separator);
    if (sep != 0) {
        index = mp_atoi(sep + 1);
        if (index < 26) {
            if (mp_strncmp(key, config_key_ma, 2) == 0) {
                handled = 1;
                mp_weapon_tuning.ints[index] = mp_atoi(value_text);
            } else if (mp_strncmp(key, config_key_mps, 3) == 0) {
                handled = 1;
                mp_weapon_tuning.floats_b[index] = func_131ED8(mp_atof(value_text));
            } else if (mp_strncmp(key, config_key_sps, 3) == 0) {
                handled = 1;
                mp_weapon_tuning.floats_c[index] = func_131ED8(mp_atof(value_text));
            } else if (mp_strncmp(key, config_key_gd1, 3) == 0) {
                handled = 1;
                mp_weapon_tuning.floats_d[index] = func_131ED8(mp_atof(value_text));
            } else if (mp_strncmp(key, config_key_gd2, 3) == 0) {
                handled = 1;
                mp_weapon_tuning.floats_e[index] = func_131ED8(mp_atof(value_text));
            }
        }
    } else {
        number = func_131ED8(mp_atof(value_text));
        if (mp_strcmp(key, config_key_bdd) == 0) {
            handled = 1;
            mp_weapon_tuning.floats_f[0] = number;
        } else if (mp_strcmp(key, config_key_bpd) == 0) {
            handled = 1;
            mp_weapon_tuning.floats_f[1] = number;
        } else if (mp_strcmp(key, config_key_fdd) == 0) {
            handled = 1;
            mp_weapon_tuning.floats_f[2] = number;
        } else if (mp_strcmp(key, config_key_fpd) == 0) {
            handled = 1;
            mp_weapon_tuning.floats_f[3] = number;
        } else if (mp_strcmp(key, config_key_td) == 0) {
            handled = 1;
            mp_weapon_tuning.floats_f[4] = number;
        }
    }
    return handled;
}
/* localdecomp:end func_L39_00672470 */
