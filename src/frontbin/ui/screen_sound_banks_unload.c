#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/screen_sound_banks_unload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

extern void func_0013CA20(void);
extern void snd_queue_command_06(s32);
extern void func_0013CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_08(void);
extern u32 transition_sound_bank_count;
extern s32 transition_sound_unload_handles[];
extern s32 transition_load_started[];
/* localdecomp:start func_003BB968 */
__asm__(".extern D_001D8CE0, 4");
extern s32 transition_sound_unload_handles_003BB968[] __attribute__((section(".sdata")));
extern s32 transition_load_started_003BB968;
/* Unloads (probably) every screen sound bank but the first, waits for the sound system to finish
   and clears the level transition flag `transition_load_started`. */
void screen_sound_banks_unload(void) {
    s32 busy;
    u32 i;

    func_0013CA20();
    for (i = 1; i < transition_sound_bank_count; i++) {
        snd_queue_command_06(transition_sound_unload_handles_003BB968[i - 1]);
    }
    func_0013CA28();
    do {
        busy = snd_Pump();
    } while (busy);
    snd_queue_command_08();
    transition_load_started_003BB968 = 0;
}
/* localdecomp:end func_003BB968 */
