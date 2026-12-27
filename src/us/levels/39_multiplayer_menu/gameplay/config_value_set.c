#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0057C5A0 */
extern u8 config_key_enable_cs_us[];
extern u8 config_key_enable_csdc_us[];
extern u8 config_key_csblk_prefix_us[];
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C[0xC0];
} ConsistencyCheckConfig;

extern ConsistencyCheckConfig consistency_check_config_us;
extern s32 mp_atoi_us(s32);
extern s32 mp_strcmp_us(s32, s32);
extern s32 mp_strncmp_us(u8 *, u8 *, s32);

/* Parses one key and value from a saved-settings line: stores the value in the first or second
 * global field for two fixed keys, or in an indexed array slot (below 192) for the keyed prefix;
 * always returns 0. */
s32 config_value_set_us(s32 key, s32 arg1) {
    s32 value = mp_atoi_us(arg1);
    u32 idx;

    if (mp_strcmp_us(key, (s32)config_key_enable_cs_us) == 0) {
        consistency_check_config_us.unk_00 = value;
    } else if (mp_strcmp_us(key, (s32)config_key_enable_csdc_us) == 0) {
        consistency_check_config_us.unk_04 = value;
    } else if (mp_strncmp_us((u8 *)key, config_key_csblk_prefix_us, 5) == 0) {
        idx = mp_atoi_us(key + 5);
        if (idx < 0xC0) {
            consistency_check_config_us.unk_0C[idx] = value;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0057C5A0 */
