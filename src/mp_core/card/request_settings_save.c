#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mp_pack_save_block();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_request_settings_save */
extern struct MpMemcardBlock mp_memcard_block;
typedef struct {
    /* 0x000 */ u8 unk_00[0x148];
    /* 0x148 */ s32 selectedCard;
    /* 0x14C */ u8 unk_14C[0x10];
    /* 0x15C */ s32 state;
    /* 0x160 */ u8 unk_160[4];
    /* 0x164 */ s32 request;
    /* 0x168 */ s32 requestCard;
    /* 0x16C */ u8 unk_16C[8];
    /* 0x174 */ s32 buffer;
    /* 0x178 */ u8 unk_178[4];
    /* 0x17C */ s32 saveEnabled;
} SettingsSave;
__asm__(".extern mp_settings_bindings, 4");
extern s32 mp_settings_bindings;
__asm__(".extern mp_settings_save_clock, 16");
extern s32 mp_settings_save_clock;
extern u8 mp_card_io_buffer[];
extern void sce_cd_read_clock(void *);
extern void clock_to_local_time(void *);
/*
 * Pack multiplayer settings for the selected card when saving is enabled and the worker is free.
 * Return whether request 34 is queued.
 */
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
