#include "names/us/frontbin.h"
/* Adapted from nonmatching/frontbin/func_003C1600.c, NTSC decomp draft
 * at commit 13cf5c5; native symbols and extent verified against NTSC retail. */
#include "common.h"

/* localdecomp:start func_U_003BC0F0 */
typedef struct {
    u8 text0[0x10], text1[0x10], text2[0x10];
    s32 state, value34, value38, value3C, enabled, argument, timer, duration, value50;
    u8 padding54[0xC];
    s8 flag;
} State_003BC0F0;
typedef struct {
    u8 padding0[0x1AF8];
    s32 unavailable;
    u8 padding1AFC[0x18];
    s32 value1B14, value1B18, value1B1C;
} Settings_003BC0F0;
extern State_003BC0F0 results_screen_state_us[];
extern Settings_003BC0F0 hero_us[];
extern u8 D_U_001D90B8;
extern s32 text_get(s32);
extern s32 libc_strcpy(void *, s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load(s32, void *);

s32 results_screen_init(s32 argument, s32 enabled) {
    State_003BC0F0 *state = results_screen_state_us;
    Settings_003BC0F0 *settings;
    libc_strcpy(state->text0, text_get(0x1645));
    libc_strcpy(state->text1, text_get(0x1646));
    libc_strcpy(state->text2, text_get(0xF07));
    state->state = 0;
    settings = hero_us;
    state->value34 = settings->value1B14;
    state->value38 = settings->value1B1C;
    state->value3C = settings->value1B18;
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
        results_screen_state_us->value50 = 0;
        *(s32 *)0x001D4B4C = 0;
    } else {
        results_screen_state_us->timer = 0;
        results_screen_state_us->duration = 0x3C;
        screen_sound_banks_load(3, &D_U_001D90B8);
    }
    return 1;
}
/* localdecomp:end func_U_003BC0F0 */
