#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/level_display_name_format.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void func_003BB7B0(s32);
extern s32 sce_gs_sync_v(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 snd_Pump(void);

LINKER_REMNANT("asm/remnants", func_003BB670);

/* localdecomp:start func_003BB678 */
/* Always returns 0. */
s32 func_003BB678(void) {
    return 0;
}
/* localdecomp:end func_003BB678 */

/* localdecomp:start func_003BB680 */
typedef struct { s32 f0; s32 f4; } LevelTextIds;
extern LevelTextIds message_screen_text_ids[];
extern s32 message_screen_fallback_text_id_alt[];
extern char level_name_prefixed_format[];
extern char level_name_plain_format[];
extern s32 text_get();
extern void libc_sprintf();
/* Writes the level's display name into buf and returns buf. Most levels get the text 0xE2 in
   front of the name; levels 2, 5, 10 and 23 to 26 get the name alone. */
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
        level_name = text_get(level > 0 ? message_screen_text_ids[level % 60].f4 : message_screen_fallback_text_id_alt[0]);
        libc_sprintf(buf, fmt, prefix, level_name);
    } else {
        fmt2 = level_name_plain_format;
        level_name = text_get(level > 0 ? message_screen_text_ids[level % 60].f4 : message_screen_fallback_text_id_alt[0]);
        libc_sprintf(buf, fmt2, level_name);
    }
    return buf;
}
/* localdecomp:end func_003BB680 */

/* localdecomp:start func_003BB7B0 */
extern u8 D_001D8CB0;
/* Stores value in D_001D8CB0. */
void func_003BB7B0(s32 value) {
    D_001D8CB0 = value;
}
/* localdecomp:end func_003BB7B0 */

/* localdecomp:start func_003BB7B8 */
extern s32 level_transition_destination;
/* Returns the level a level transition is going to. */
s32 transition_destination_level(void) {
    return level_transition_destination;
}
/* localdecomp:end func_003BB7B8 */

/* localdecomp:start func_003BB7C0 */
extern s32 level_transition_origin;
/* Returns the level a level transition came from. */
s32 transition_source_level(void) {
    return level_transition_origin;
}
/* localdecomp:end func_003BB7C0 */

/* localdecomp:start func_003BB7C8 */
extern void func_13BC30(s32, void *, unsigned long);
extern void callback_store_result();
extern void flush_cache_syscall();
/* Loads a sound bank from bank_data and waits, pumping the sound system each frame, until the
   completion callback has written the result to handle. */
void sound_bank_load_blocking(s32 bank_data, s32 *handle) {
    s32 pending;
    *handle = -1;
    func_13BC30(bank_data, callback_store_result, (u32)handle);
    pending = -1;
    do {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        ((s32 (*)(void))snd_Pump)();
    } while (*handle == pending);
}
/* localdecomp:end func_003BB7C8 */

/* localdecomp:start func_003BB838 */
/* Sound completion callback: stores the result at the address passed as user data. */
void sound_store_result(s32 result, long dest) {
    *(s32 *)dest = result;
}
/* localdecomp:end func_003BB838 */

extern s32 transition_sound_bank_count_003BB848;
extern s32 D_001DA1F0_003BB848[1];
extern s32 transition_bank_slot_map_003BB848[1];
extern s32 transition_bank_handles_003BB848[1];
extern void func_13CA20();
extern void func_13CA28();
extern void snd_Pump_003BB848();
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, long);
/* localdecomp:start func_003BB848 */
/* from the boot_elf twin func_003BBC00 (src/boot_elf/text/3BB948.c) */
extern void sound_store_result(s32, long);
__asm__(".extern D_001DA218_003BB848, 16");
__asm__(".extern D_001DA240_003BB848, 16");
__asm__(".extern D_001DA1F0_003BB848, 16");
/* Plays the first sound of bank number index at full volume and stores its handle. Does nothing
   for an index out of range. */
void screen_sound_play(s32 index) {
    s32 bank;
    s32 *handle;
    if (index >= 0 && index < transition_sound_bank_count_003BB848) {
        bank = transition_bank_slot_map_003BB848[index];
        handle = &transition_bank_handles_003BB848[bank];
        *handle = -1;
        func_13CA20();
        snd_queue_command_11(D_001DA1F0_003BB848[bank], 0, 1024, 0, 0, 0, sound_store_result, (long)handle);
        func_13CA28();
        snd_Pump_003BB848();
    }
}
/* localdecomp:end func_003BB848 */

/* localdecomp:start func_003BB8F0 */
extern int transition_sound_bank_count_003BB8F0;
extern int transition_bank_slot_map[];
extern int transition_bank_handles[];
extern void snd_queue_command_1b(int, int, int);

/* Sets the volume (1.0 is full) of the sound playing for bank number index, if there is one. */
void screen_sound_set_volume(float volume, int index) {
    int handle;
    register int offset __asm__("$3");
    register int *bank_map __asm__("$2");
    register int *handles __asm__("$4");
    register int invalid __asm__("$5");

    if (index >= 0 && index < transition_sound_bank_count_003BB8F0) {
        offset = index * 4;
        __asm__ volatile("" : "+r"(offset));
        bank_map = transition_bank_slot_map;
        offset += (int)bank_map;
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
/* localdecomp:end func_003BB8F0 */
