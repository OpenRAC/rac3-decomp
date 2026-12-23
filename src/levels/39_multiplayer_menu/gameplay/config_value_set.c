#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0057D548 */
/*
 * config_value_set: One handler of the menu's name/value command chain (`mp_news_apply_setting` tries
 * the handlers in turn). Reads the integer in text (`mp_atoi`). If the command name matches
 * the first string (`config_key_enable_cs`) it stores the value in `consistency_check_config`.unk0; if it matches the
 * second (`config_key_enable_csdc`), in unk4; if it begins with the five characters at `config_key_csblk_prefix` it
 * reads an index from the rest of the name and stores the value in the 0xC0-entry table unkC
 * when the index is below 0xC0. Always returns 0.
 */
extern u8 config_key_enable_cs[];
extern u8 config_key_enable_csdc[];
extern u8 config_key_csblk_prefix[];
typedef struct {
    s32 first;
    s32 second;
    s32 unk8;
    s32 indexed[0xC0];
} ConsistencyCheckConfig;

extern ConsistencyCheckConfig consistency_check_config;
extern s32 mp_atoi(s32);
extern s32 mp_strcmp(s32, s32);
extern s32 mp_strncmp(u8 *, u8 *, s32);

s32 config_value_set(s32 name, s32 text) {
    s32 value = mp_atoi(text);
    u32 index;

    if (mp_strcmp(name, (s32)config_key_enable_cs) == 0) {
        consistency_check_config.first = value;
    } else if (mp_strcmp(name, (s32)config_key_enable_csdc) == 0) {
        consistency_check_config.second = value;
    } else if (mp_strncmp((u8 *)name, config_key_csblk_prefix, 5) == 0) {
        index = mp_atoi(name + 5);
        if (index < 0xC0) {
            consistency_check_config.indexed[index] = value;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0057D548 */
