#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of `mp_quick_select_draw` (src/levels/39_multiplayer_menu/L39_00672470.c) */
/* localdecomp:start func_L39_0066FB20 */
typedef struct {
    s16 a[26];
    f32 b[25];
    f32 c[25];
    f32 d[25];
    f32 e[25];
    f32 f[5];
} ConfigArrays;
extern ConfigArrays mp_weapon_tuning_us;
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
extern char *func_00120EE8(char *, char *);
extern s32 func_00118F88(char *);
extern s32 func_00120B70(char *, char *, s32);
extern s32 func_00118F70(char *);
extern f32 func_00131ED8(s32);
extern s32 func_001205B0(char *, char *);

/* Parses one key and value string of a config: keys with a numeric suffix below 26 store an int or
 * float into one of five arrays of `mp_weapon_tuning_us`, and plain keys store a float into f[0] to f[4].
 * Returns 1 when the key was recognised, else 0. */
s32 config_array_set(char *key, char *val) {
    s32 ret = 0;
    char *p;
    u32 i;
    f32 v;

    p = func_00120EE8(key, config_index_separator_us);
    if (p != 0) {
        i = func_00118F88(p + 1);
        if (i < 26) {
            if (func_00120B70(key, config_key_ma_us, 2) == 0) {
                ret = 1;
                mp_weapon_tuning_us.a[i] = func_00118F88(val);
            } else if (func_00120B70(key, config_key_mps_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.b[i] = func_00131ED8(func_00118F70(val));
            } else if (func_00120B70(key, config_key_sps_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.c[i] = func_00131ED8(func_00118F70(val));
            } else if (func_00120B70(key, config_key_gd1_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.d[i] = func_00131ED8(func_00118F70(val));
            } else if (func_00120B70(key, config_key_gd2_us, 3) == 0) {
                ret = 1;
                mp_weapon_tuning_us.e[i] = func_00131ED8(func_00118F70(val));
            }
        }
    } else {
        v = func_00131ED8(func_00118F70(val));
        if (func_001205B0(key, config_key_bdd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.f[0] = v;
        } else if (func_001205B0(key, config_key_bpd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.f[1] = v;
        } else if (func_001205B0(key, config_key_fdd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.f[2] = v;
        } else if (func_001205B0(key, config_key_fpd_us) == 0) {
            ret = 1;
            mp_weapon_tuning_us.f[3] = v;
        } else if (func_001205B0(key, D_L39_00246600_0066FB20) == 0) {
            ret = 1;
            mp_weapon_tuning_us.f[4] = v;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_0066FB20 */
