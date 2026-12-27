#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/audio/transition_sound_banks_unload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0013CA20(void);
extern void snd_queue_command_06(s32);
extern void func_0013CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_08(void);
extern u32 transition_sound_bank_count;
extern s32 transition_sound_unload_handles[];
/* localdecomp:start func_003BBD20 */
__asm__(".extern D_001D8CE0, 4");
extern s32 transition_load_started __attribute__((section(".data")));
/* Unloads the transition's sound banks except the first, waits for the sound system to finish
   and clears `transition_load_started`. */
void screen_sound_banks_unload(void) {
    u32 i;
    s32 *bank;
    func_0013CA20();
    i = 1;
    if (i < transition_sound_bank_count) {
        bank = transition_sound_unload_handles;
        do {
            snd_queue_command_06(*bank);
            bank++;
            i++;
        } while (i < transition_sound_bank_count);
    }
    func_0013CA28();
    while (snd_Pump()) {
    }
    snd_queue_command_08();
    transition_load_started = 0;
}
/* localdecomp:end func_003BBD20 */
