#include "names/us/frontbin.h"
#include "structs/hero.h"
/* Adapted from the NTSC decomp. */
#include "common.h"
#include "version.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_U_003BC0F0 */
typedef struct {
    u8 padding0[0x1AF8];
    s32 unavailable;
    u8 padding1AFC[0x18];
    s32 value1B14, value1B18, value1B1C;
} Settings;
extern struct ResultsScreenState results_screen_state_us[];
extern struct Hero hero_us;
extern u8 D_U_001D90B8;
extern s32 text_get(s32);
extern s32 libc_strcpy(void *, s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, void *);

/* Sets up the panel state at `results_screen_state`, probably an end-of-challenge results screen:
   loads its three label strings and copies the time and two totals from the hero data. title is
   the panel image index; show_tally selects the full results panel rather than the emblem
   animation. Returns 1. */
s32 results_screen_init(s32 argument, s32 enabled) {
    struct ResultsScreenState *state = results_screen_state_us;
    Settings *settings;
    libc_strcpy(state->text0, text_get(0x1645));
    libc_strcpy(state->text1, text_get(0x1646));
    libc_strcpy(state->text2, text_get(0xF07));
    *(s32 *)&state->state = 0;
    settings = ((Settings *)&hero_us);
    state->value34 = settings->value1B14;
    state->value38 = settings->value1B1C;
    state->value3_c = settings->value1B18;
    state->enabled = enabled;
    if (enabled != 0 && settings->unavailable != 0) {
        state->enabled = 0;
    }
    results_screen_state_us->argument = argument;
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
        screen_sound_banks_load(3, &D_U_001D90B8);
    }
    return 1;
}
/* localdecomp:end func_U_003BC0F0 */
