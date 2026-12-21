#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_pack_save_block();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_request_settings_save */
typedef struct { s32 port; u8 p4[0x20]; struct { s32 recordErrors; u8 p28[0x9C]; } cards[1]; } CardResults;
extern CardResults mp_memcard_block;
typedef struct { u8 p0[0x148]; s32 selectedCard; u8 p14C[0x10]; s32 state; u8 p160[4]; s32 request; s32 requestCard; u8 p16C[8]; s32 buffer; u8 p178[4]; s32 saveEnabled; } SettingsSave;
__asm__(".extern mp_settings_bindings, 4");
extern s32 mp_settings_bindings;
__asm__(".extern mp_settings_save_clock, 16");
extern s32 mp_settings_save_clock;
extern u8 mp_card_io_buffer[];
extern void sce_cd_read_clock(void *);
extern void clock_to_local_time(void *);
/* mp_request_settings_save: Pack multiplayer settings for the selected card when saving is
   enabled and the worker is free. Return whether request 34 is queued. */
s32 mp_request_settings_save(void) {
    sce_cd_read_clock(&mp_settings_save_clock);
    clock_to_local_time(&mp_settings_save_clock);
    if (((SettingsSave *)&mp_memcard_block)->selectedCard == -1) return 0;
    if (((SettingsSave *)&mp_memcard_block)->saveEnabled != 0 && ((SettingsSave *)&mp_memcard_block)->state < 3 && ((SettingsSave *)&mp_memcard_block)->request < 0) {
        ((SettingsSave *)&mp_memcard_block)->buffer = (s32)mp_card_io_buffer;
        mp_pack_save_block(mp_card_io_buffer, 0, &mp_settings_bindings);
        if (((SettingsSave *)&mp_memcard_block)->request < 0) {
            ((SettingsSave *)&mp_memcard_block)->request = 0x22;
            ((SettingsSave *)&mp_memcard_block)->requestCard = ((SettingsSave *)&mp_memcard_block)->selectedCard;
        }
    }
    return ((SettingsSave *)&mp_memcard_block)->request == 0x22;
}
/* localdecomp:end mp_request_settings_save */
