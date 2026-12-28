#include "names/us/boot_elf.h"
#include "structs/hero.h"
/* Adapted from the NTSC decomp. */
#include "common.h"
#include "version.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_U_003C18B0 */
typedef struct {
    u8 reserved0[0x1AF8];
    s32 unk_1AF8;
    u8 reserved1AFC[0x18];
    s32 unk_1B14, unk_1B18, unk_1B1C;
} Settings_C18B0;
extern struct ResultsScreenState results_screen_state_us[];
extern struct Hero hero_us;
extern u8 results_sound_bank_list_us;
extern s32 text_get(s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, s32);
extern s32 libc_strcpy(void *, s32);

/*
 * Sets up the results screen: its titles, the values from the hero's data and the start of its
 * timer, and loads its first data chunk.
 */
s32 results_panel_setup_us(s32 value, s32 enabled) {
    struct ResultsScreenState *state = results_screen_state_us;
    Settings_C18B0 *settings;
    libc_strcpy(state->text0, text_get(0x1645));
    libc_strcpy(state->text1, text_get(0x1646));
    libc_strcpy(state->text2, text_get(0xF07));
    *(s32 *)&state->state = 0;
    settings = ((Settings_C18B0 *)&hero_us);
    state->value34 = settings->unk_1B14;
    state->value38 = settings->unk_1B1C;
    state->value3_c = settings->unk_1B18;
    state->enabled = enabled;
    if (enabled != 0 && settings->unk_1AF8 != 0) {
        state->enabled = 0;
    }
    results_screen_state_us->argument = value;
    results_screen_state_us->flag = 0;
    screen_chunk_load(0, 0);
    if (results_screen_state_us->enabled == 0) {
        results_screen_state_us->timer = 0;
        results_screen_state_us->duration = 0x3C;
        *(s32 *)&results_screen_state_us->value50 = 0;
        *(s32 *)CORE_ADDRESS(0x001D4B4C) = 0;
    } else {
        results_screen_state_us->timer = 0;
        results_screen_state_us->duration = 0x3C;
        screen_sound_banks_load(3, (s32)&results_sound_bank_list_us);
    }
    return 1;
}
/* localdecomp:end func_U_003C18B0 */
