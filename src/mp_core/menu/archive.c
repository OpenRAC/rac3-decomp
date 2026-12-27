#include "common.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_startup_hook_stub(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_002877A0);
/* localdecomp:start mp_menus_loader */
extern s32 mp_submit_menu_read();
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u32 commonBank;
    /* 0x94 */ u32 menuBank;
} MenuBanks;
extern struct MpDiscDirectory mp_disc_directory;
extern MenuBanks mp_sound_state[];
extern s32 mp_menu_read_buffer_end[];
extern s32 mp_menu_read_polls;
extern s32 mp_menu_read_retry;
extern s32 mp_disc_read_mode;
extern s32 mp_menu_load_state;
extern s32 mp_menu_first_buffer;
extern s32 mp_menu_second_buffer;
typedef struct {
    /* 0x00 */ s32 pending;
    /* 0x04 */ s32 firstBuffer;
} LoadBuffers;
extern LoadBuffers mp_menu_first_buffer_002877A8;
__asm__(".extern mp_menu_first_buffer_002877A8, 16");
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern s32 sound_disc_sync(s32);
extern s32 sound_disc_break(void);
extern s32 mp_sce_cd_get_error(void);
extern void mp_set_menu_sound_parameter(void);
extern void mp_load_common_bank(void);
extern void mp_load_level_bank(s32);
extern void sound_resolve_bank_references(void);
/*
 * Advance the level 39 loader by one step. Read two assets and start each sound bank in turn.
 * Return 0 while waiting and 1 after the second handle arrives.
 */
s32 mp_menus_loader(void) {
    sound_before_pump_stub();
    sound_pump();
    if (sound_disc_sync(1) != 0) {
        mp_menu_read_polls++;
        if (mp_disc_read_mode != 1) return 0;
        if (mp_menu_read_polls < 0x2D1) return 0;
        mp_menu_read_retry = mp_disc_read_mode;
        mp_disc_read_mode = 0;
        if (mp_menu_load_state < 3) mp_menu_load_state--;
        sound_disc_break();
        return 0;
    }
    if (mp_sce_cd_get_error() != 0) {
        if (mp_menu_read_retry == 0) {
            mp_menu_read_retry = 1;
            mp_disc_read_mode = 0;
            if (mp_menu_load_state < 3) mp_menu_load_state--;
        }
    }
    switch (mp_menu_load_state) {
    case 0: {
        struct MpDiscDirectory *disc = &mp_disc_directory;
        u32 pageMask = 0xFFFFF000;
        s32 secondBuffer, bytes, firstBuffer;
        bytes = ((disc->second_sectors << 11) + 0xFFF) & pageMask;
        secondBuffer = mp_menu_read_buffer_end[0] - bytes;
        mp_menu_second_buffer = secondBuffer;
        bytes = ((disc->first_sectors << 11) + 0xFFF) & pageMask;
        firstBuffer = secondBuffer - bytes;
        mp_menu_first_buffer_002877A8.firstBuffer = firstBuffer;
        mp_submit_menu_read(firstBuffer, disc->first_sector + disc->base_sector_79A4, disc->first_sectors);
        mp_menu_load_state++;
        break;
    }
    case 1: {
        struct MpDiscDirectory *disc = &mp_disc_directory;
        mp_submit_menu_read(mp_menu_second_buffer, disc->second_sector + disc->base_sector_79A4, disc->second_sectors);
        mp_menu_load_state++;
        break;
    }
    case 2:
        if (mp_menu_first_buffer != 0) return 0;
        mp_set_menu_sound_parameter();
        mp_load_common_bank();
        mp_menu_load_state++;
        break;
    /* The asynchronous bank loader leaves its handle at -1 until completion. */
    case 3:
        sound_pump();
        if (mp_sound_state[0].commonBank == 0xFFFFFFFF) break;
        mp_menu_load_state++;
        break;
    case 4:
        mp_load_level_bank(0);
        mp_menu_load_state++;
        break;
    case 5:
        sound_pump();
        if (mp_sound_state[0].menuBank == 0xFFFFFFFF) return 0;
        sound_resolve_bank_references();
        return 1;
    }
    return 0;
}
/* localdecomp:end mp_menus_loader */
LINKER_REMNANT("asm/mp_core/remnants", func_002879E0);

/* localdecomp:start mp_startup_hook_stub */
/* Return immediately. Front-end initialization calls this hook before selecting the language. */
void mp_startup_hook_stub(void) {
}
/* localdecomp:end mp_startup_hook_stub */

LINKER_REMNANT("asm/mp_core/remnants", func_00287A10);
