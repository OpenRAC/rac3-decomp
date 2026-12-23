#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00675830 (src/levels/shared/L39_00674398.c): 4 -> 5; 25 -> 30 */
/* localdecomp:start func_L39_00672E98 */
typedef struct MpQuickSelectItem {
    u8 pad0[0x48];
    s16 h48;
    s16 h4A;
    u8 pad4C[0xC];
    s32 w58;
    s32 w5C;
    u8 pad60[0x10];
    s32 w70;
    s32 w74;
    s32 w78;
    u8 pad7C[0x14];
} MpQuickSelectItem;

extern MpQuickSelectItem mp_hud_item_table_us[];
extern u8 quick_select_second_page_timers_mp_us[8];
extern u8 *hero_local_get(s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void mp_quick_select_fill(u8 *);

/* Sets up a 0x50-byte slot record: looks up its owner via `hero_local_get`, sets that slot's byte
 * in `quick_select_second_page_timers_mp_us` to 5 or 0 depending on mask bits, then resets the record's position and size
 * fields. */
void mp_quick_select_open_us(MpQuickSelectItem *p) {
    s32 i = p - mp_hud_item_table_us - 8;
    u8 *s = hero_local_get(i);
    u8 *q;
    s32 m = hero_pad_button_for_mp_us(8, *(s32 *)(s + 0x2544)) | 2;

    q = *(u8 **)(s + 0x2534);
    if ((*(u32 *)(q + 0x1C0) & m) != 0) {
        *(s32 *)(q + 0x1C4) = 0;
        quick_select_second_page_timers_mp_us[i] = 5;
    } else {
        quick_select_second_page_timers_mp_us[i] = 0;
    }
    mp_quick_select_fill(s);
    p->w58 = 0xD2;
    p->w5C = 0xC8;
    p->w74 = -2;
    p->w78 = 0x1E;
    p->h48 = 0;
    p->h4A = 0;
    p->w70 = 0;
}
/* localdecomp:end func_L39_00672E98 */
