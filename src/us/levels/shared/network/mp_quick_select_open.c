#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `mp_quick_select_open`. Constants changed from PAL to NTSC-U: 4 -> 5; 25 ->
 * 30.
 */
/* localdecomp:start func_L39_00672E98 */

extern struct MpHudItemTable mp_hud_item_table_us[];
extern u8 quick_select_second_page_timers_mp_us[8];
extern struct MpHero *hero_local_get_us(s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void mp_quick_select_fill(struct MpHero *);

/* Sets up a 0x50-byte slot record: looks up its owner via `hero_local_get_us`, sets that slot's byte
 * in `quick_select_second_page_timers_mp_us` to 5 or 0 depending on mask bits, then resets the record's position and size
 * fields. */
void mp_quick_select_open_us(struct MpHudItemTable *p) {
    s32 i = p - mp_hud_item_table_us - 8;
    struct MpHero *s = hero_local_get_us(i);
    struct MpQuickSelectRecord *q;
    s32 m = hero_pad_button_for_mp_us(8, s->player_index) | 2;

    q = s->pad;
    if ((q->unk_1C0 & m) != 0) {
        q->unk_1C4 = 0;
        quick_select_second_page_timers_mp_us[i] = 5;
    } else {
        quick_select_second_page_timers_mp_us[i] = 0;
    }
    mp_quick_select_fill(s);
    p->unk_58 = 0xD2;
    p->unk_5C = 0xC8;
    p->unk_74 = -2;
    p->unk_78 = 0x1E;
    p->unk_48 = 0;
    p->unk_4A = 0;
    p->unk_70 = 0;
}
/* localdecomp:end func_L39_00672E98 */
