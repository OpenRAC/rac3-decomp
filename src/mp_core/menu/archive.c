#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_startup_hook_stub(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_002877A0);
/* localdecomp:start mp_menus_loader */
extern s32 mp_submit_menu_read();
typedef struct { u8 p0[0x79A4]; s32 baseSector; u8 p79A8[8]; s32 firstSector; s32 firstSectors; u8 p79B8[8]; s32 secondSector; s32 secondSectors; } MenuDisc;
typedef struct { u8 p0[0x90]; u32 commonBank; u32 menuBank; } MenuBanks;
extern MenuDisc mp_disc_directory;
extern MenuBanks mp_sound_state[];
extern s32 mp_menu_read_buffer_end[];
extern s32 mp_menu_read_polls;
extern s32 mp_menu_read_retry;
extern s32 mp_disc_read_mode;
extern s32 mp_menu_load_state;
extern s32 mp_menu_first_buffer;
extern s32 mp_menu_second_buffer;
typedef struct { s32 pending; s32 firstBuffer; } LoadBuffers;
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
/* mp_menus_loader: Advance the level 39 loader by one step. Read two assets and start each
   sound bank in turn. Return 0 while waiting and 1 after the second handle arrives. */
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
        MenuDisc *disc = &mp_disc_directory;
        u32 pageMask = 0xFFFFF000;
        s32 secondBuffer, bytes, firstBuffer;
        bytes = ((disc->secondSectors << 11) + 0xFFF) & pageMask;
        secondBuffer = mp_menu_read_buffer_end[0] - bytes;
        mp_menu_second_buffer = secondBuffer;
        bytes = ((disc->firstSectors << 11) + 0xFFF) & pageMask;
        firstBuffer = secondBuffer - bytes;
        mp_menu_first_buffer_002877A8.firstBuffer = firstBuffer;
        mp_submit_menu_read(firstBuffer, disc->firstSector + disc->baseSector, disc->firstSectors);
        mp_menu_load_state++;
        break;
    }
    case 1: {
        MenuDisc *disc = &mp_disc_directory;
        mp_submit_menu_read(mp_menu_second_buffer, disc->secondSector + disc->baseSector, disc->secondSectors);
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
/* mp_startup_hook_stub: Return immediately. Front-end initialization calls this hook before
   selecting the language. */
void mp_startup_hook_stub(void) {
}
/* localdecomp:end mp_startup_hook_stub */

LINKER_REMNANT("asm/mp_core/remnants", func_00287A10);
