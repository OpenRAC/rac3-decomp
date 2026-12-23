#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0057D548 (src/levels/39_multiplayer_menu/L39_0057D548.c) */
/* localdecomp:start func_L39_0057C5A0 */
extern u8 config_key_enable_cs_us[];
extern u8 config_key_enable_csdc_us[];
extern u8 config_key_csblk_prefix_us[];
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[0xC0];
} ConsistencyCheckConfig;

extern ConsistencyCheckConfig consistency_check_config_us;
extern s32 func_00118F88(s32);
extern s32 func_001205B0(s32, s32);
extern s32 func_00120B70(u8 *, u8 *, s32);

/* Parses one key and value from a saved-settings line: stores the value in the first or second
 * global field for two fixed keys, or in an indexed array slot (below 192) for the keyed prefix;
 * always returns 0. */
s32 config_value_set(s32 arg0, s32 arg1) {
    s32 value = func_00118F88(arg1);
    u32 idx;

    if (func_001205B0(arg0, (s32)config_key_enable_cs_us) == 0) {
        consistency_check_config_us.unk0 = value;
    } else if (func_001205B0(arg0, (s32)config_key_enable_csdc_us) == 0) {
        consistency_check_config_us.unk4 = value;
    } else if (func_00120B70((u8 *)arg0, config_key_csblk_prefix_us, 5) == 0) {
        idx = func_00118F88(arg0 + 5);
        if (idx < 0xC0) {
            consistency_check_config_us.unkC[idx] = value;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0057C5A0 */
