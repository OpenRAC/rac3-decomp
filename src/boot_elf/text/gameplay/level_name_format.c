#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/level_name_format.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003BBB68(s32);
extern s32 sce_gs_sync_v(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 snd_Pump(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BBA28);

/* localdecomp:start func_003BBA30 */
/* Returns 0. */
s32 func_003BBA30(void) {
    return 0;
}
/* localdecomp:end func_003BBA30 */

/* localdecomp:start func_003BBA38 */
typedef struct { s32 f0; s32 f4; } LevelTextIds;
extern LevelTextIds message_screen_text_ids[];
extern s32 level_fallback_name_text_id[];
extern char level_name_prefixed_format[];
extern char level_name_plain_format[];
extern s32 text_get();
extern void libc_sprintf();
/* Writes level n's display name into buf and returns buf. Most levels get a common prefix string
   (id 0xE2) before the name; levels 2, 5, 10 and 23 to 26 do not. */
char *level_display_name_format(char *buf, s32 level) {
    s32 has_prefix;
    s32 prefix;
    s32 level_name;
    char *fmt2;
    char *fmt;
    switch (level) {
    case 2:
    case 5:
    case 10:
    case 23:
    case 24:
    case 25:
    case 26:
        has_prefix = 0;
        break;
    default:
        has_prefix = 1;
        break;
    }
    if (has_prefix != 0) {
        fmt = level_name_prefixed_format;
        prefix = text_get(0xE2);
        level_name = text_get(level > 0 ? message_screen_text_ids[level % 60].f4 : level_fallback_name_text_id[0]);
        libc_sprintf(buf, fmt, prefix, level_name);
    } else {
        fmt2 = level_name_plain_format;
        level_name = text_get(level > 0 ? message_screen_text_ids[level % 60].f4 : level_fallback_name_text_id[0]);
        libc_sprintf(buf, fmt2, level_name);
    }
    return buf;
}
/* localdecomp:end func_003BBA38 */

/* localdecomp:start func_003BBB68 */
extern u8 D_001D8CB0;
/* Sets the byte D_001D8CB0. */
void func_003BBB68(s32 value) {
    D_001D8CB0 = value;
}
/* localdecomp:end func_003BBB68 */

/* localdecomp:start func_003BBB70 */
extern s32 transition_destination_level_id;
/* Returns the level the current level transition goes to. */
s32 transition_destination_level(void) {
    return transition_destination_level_id;
}
/* localdecomp:end func_003BBB70 */

/* localdecomp:start func_003BBB78 */
extern s32 transition_source_level_id;
/* Returns the level the current level transition comes from. */
s32 transition_source_level(void) {
    return transition_source_level_id;
}
/* localdecomp:end func_003BBB78 */

/* localdecomp:start func_003BBB80 */
extern void func_13BC30(s32, void *, unsigned long);
extern void callback_store_result();
extern void flush_cache_syscall();
/* Loads the sound bank at address a and waits, pumping the sound system, until its handle is
   written to *p. */
void sound_bank_load_blocking(s32 bank_data, s32 *handle_out) {
    s32 pending;
    *handle_out = -1;
    func_13BC30(bank_data, callback_store_result, (u32)handle_out);
    pending = -1;
    do {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        ((s32 (*)(void))snd_Pump)();
    } while (*handle_out == pending);
}
/* localdecomp:end func_003BBB80 */

/* localdecomp:start func_003BBBF0 */
/* Completion callback: stores a0 at the address given in a1. */
void sound_store_result(s32 result, long out_address) {
    *(s32 *)out_address = result;
}
/* localdecomp:end func_003BBBF0 */

extern s32 transition_sound_bank_count_003BBC00;
extern s32 transition_sound_bank[1];
extern s32 transition_bank_slot_map_003BBC00[1];
extern s32 transition_bank_handles_003BBC00[1];
extern void func_13CA20();
extern void func_13CA28();
extern void snd_Pump_003BBC00();
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, long);
/* localdecomp:start func_003BBC00 */
__asm__(".extern D_001DA218_003BBC00, 16");
__asm__(".extern D_001DA240_003BBC00, 16");
__asm__(".extern D_001DA1F0_003BBC00, 16");
/* Starts the transition's sound number index and records the playing sound's handle. Does
   nothing if index is out of range. */
void screen_sound_play(s32 index) {
    extern void sound_store_result(s32,long);
    s32 slot;
    s32 *handle_out;
    if(index>=0 && index<transition_sound_bank_count_003BBC00) {
        slot=transition_bank_slot_map_003BBC00[index];
        handle_out=&transition_bank_handles_003BBC00[slot];
        *handle_out=-1;
        func_13CA20();
        snd_queue_command_11(transition_sound_bank[slot],0,1024,0,0,0,sound_store_result,(long)handle_out);
        func_13CA28();
        snd_Pump_003BBC00();
    }
}
/* localdecomp:end func_003BBC00 */

/* localdecomp:start func_003BBCA8 */
extern int transition_sound_bank_count_003BBCA8;
extern int transition_bank_slot_map[];
extern int transition_bank_handles[];
extern void snd_queue_command_1b(int, int, int);

/* Sets the volume of the playing transition sound number index (1.0 is full), if it has a
   handle. */
void screen_sound_set_volume(float volume, int index) {
    int handle;
    register int offset __asm__("$3");
    register int *indices __asm__("$2");
    register int *handles __asm__("$4");
    register int invalid __asm__("$5");

    if (index >= 0 && index < transition_sound_bank_count_003BBCA8) {
        offset = index * 4;
        __asm__ volatile("" : "+r"(offset));
        indices = transition_bank_slot_map;
        offset += (int)indices;
        __asm__ volatile("" : "+r"(offset));
        handles = transition_bank_handles;
        __asm__ volatile("" : "+r"(handles));
        handle = handles[*(int *)offset];
        invalid = -1;
        if (handle != invalid) {
            snd_queue_command_1b(handle, (int)(volume * 1024.0f), 0);
        }
    }
}
/* localdecomp:end func_003BBCA8 */
