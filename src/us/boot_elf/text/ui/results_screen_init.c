#include "names/us/boot_elf.h"
/* Adapted from nonmatching/boot_elf/func_003C19B8.c, NTSC decomp
 * commit 13cf5c5 draft. Native symbols verified from the current map and retail.
 * Uses the inherited default assembler, without the old per-function override. */
#include "common.h"

/* localdecomp:start func_U_003C18B0 */
typedef struct {
    u8 name0[0x10];
    u8 name1[0x10];
    u8 name2[0x10];
    s32 field30, field34, field38, field3C, field40;
    s32 field44, field48, field4C, field50;
    u8 reserved54[0xC];
    s8 field60;
} TransitionLoadWords;
typedef struct {
    u8 reserved0[0x1AF8];
    s32 field1AF8;
    u8 reserved1AFC[0x18];
    s32 field1B14, field1B18, field1B1C;
} Settings_C18B0;
extern TransitionLoadWords results_screen_state_us[];
extern Settings_C18B0 hero_us[];
extern u8 results_sound_bank_list_us;
extern s32 text_get(s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, s32);
extern s32 libc_strcpy(void *, s32);

s32 results_panel_setup_us(s32 value, s32 enabled) {
    TransitionLoadWords *state = results_screen_state_us;
    Settings_C18B0 *settings;
    libc_strcpy(state->name0, text_get(0x1645));
    libc_strcpy(state->name1, text_get(0x1646));
    libc_strcpy(state->name2, text_get(0xF07));
    state->field30 = 0;
    settings = hero_us;
    state->field34 = settings->field1B14;
    state->field38 = settings->field1B1C;
    state->field3C = settings->field1B18;
    state->field40 = enabled;
    if (enabled != 0 && settings->field1AF8 != 0) {
        state->field40 = 0;
    }
    results_screen_state_us->field44 = value;
    results_screen_state_us->field60 = 0;
    screen_chunk_load(0, 0);
    if (results_screen_state_us->field40 == 0) {
        results_screen_state_us->field48 = 0;
        results_screen_state_us->field4C = 0x3C;
        results_screen_state_us->field50 = 0;
        *(s32 *)0x001D4B4C = 0;
    } else {
        results_screen_state_us->field48 = 0;
        results_screen_state_us->field4C = 0x3C;
        screen_sound_banks_load(3, (s32)&results_sound_bank_list_us);
    }
    return 1;
}
/* localdecomp:end func_U_003C18B0 */
