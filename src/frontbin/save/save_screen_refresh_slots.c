#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_refresh_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
/* --- end of declarations from other files --- */


/* localdecomp:start func_003B7390 */
extern s32 save_screen_text_buffer(u32);
extern s32 text_get();
extern s32 save_slot_counter_texts[2];
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 level_picture_id(s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern char save_slot_name_format[];
extern char save_slot_empty_date[];
extern char save_slot_time_format[];
extern char save_slot_empty_bolts[];
extern char save_slot_date_format[];
extern char save_slot_bolts_format[];
extern char save_slot_counter_format[];
typedef struct { s32 f0; s32 f4; } SaveLevelTextIds;
extern SaveLevelTextIds message_screen_text_ids[];
typedef struct {
    s32 state;
    s32 score;
    s32 count;
    s32 time;
    u8 pad10[5];
    u8 b[3];
    u8 pad18[4];
} SaveSlotSummary;
typedef struct {
    u8 pad0[0x30];
    SaveSlotSummary slots[4];
} SaveSlotSummaryBlock;
extern SaveSlotSummaryBlock memory_card_state;

/* Refreshes the text and picture of all four save slots: location name, date, play time as hours
   and minutes (capped at 99:59), bolts (capped at 9999999) and the counter (capped at 99). A
   slot whose level is 0 or less shows as empty. */
void save_screen_refresh_slots(void) {
    s32 play_frames, picture;
    s32 i;
    s32 level;
    s32 text_id;
    s32 text;
    s32 hours;
    s32 minutes;
    s32 value;

    for (i = 0; i < 4; i++) {
        gui_element_set_colour_by_id(i + 0x4C0008, 0x80808080);
        level = memory_card_state.slots[i].state;
        if (level <= 0) {
            s32 text = save_screen_text_buffer(0) + i * 0x20;
            libc_sprintf((char *)text, save_slot_name_format, text_get(0x238));
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_slot_empty_date);
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_slot_time_format, 0, 0);
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_slot_empty_bolts);
            gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
            gui_element_set_visible_by_id(i + 0x4C0040, 1);
            gui_element_set_visible_by_id(i + 0x4C0044, 0);
        } else {
            if ((u32)(level - 1) < 2 || level == 4 || level == 8 || level == 27 || level == 28 ||
                level == 9 || level == 29 || level == 5 || level == 13 || level == 23 ||
                level == 10 || level == 18 || level == 14) {
                if (level > 0) {
                    text_id = message_screen_text_ids[level % 60].f4;
                } else {
                    text_id = message_screen_text_ids[1].f4;
                }
            } else {
                if (level > 0) {
                    text_id = message_screen_text_ids[level % 60].f0;
                } else {
                    text_id = message_screen_text_ids[1].f0;
                }
            }
            text = text_get(text_id);
            libc_sprintf((char *)(save_screen_text_buffer(0) + i * 0x20), save_slot_name_format, text);
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_slot_date_format,
                          memory_card_state.slots[i].b[0], memory_card_state.slots[i].b[1], memory_card_state.slots[i].b[2]);
            play_frames = memory_card_state.slots[i].time;
            /* Play time is counted in frames at 60 per second. */
            hours = play_frames / 216000;
            minutes = play_frames / 3600 - hours * 60;
            if (hours >= 100) {
                hours = 99;
                minutes = 59;
            }
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_slot_time_format, hours, minutes);
            value = memory_card_state.slots[i].score;
            if (value > 9999999) {
                value = 9999999;
            }
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_slot_bolts_format, value);
            picture = level_picture_id(level);
            if (picture <= 0) {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
                gui_element_set_visible_by_id(i + 0x4C0040, 1);
            } else {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, picture);
                gui_element_set_visible_by_id(i + 0x4C0040, 0);
            }
            value = memory_card_state.slots[i].count;
            if (value >= 100) {
                value = 99;
            }
            if (value != 0) {
                gui_element_set_visible_by_id(i + 0x4C0044, 1);
                gui_element_set_visible_by_id(i + 0x4C0048, 1);
                libc_sprintf((char *)&save_slot_counter_texts[i], save_slot_counter_format, value);
            } else {
                gui_element_set_visible_by_id(i + 0x4C0044, 0);
                gui_element_set_visible_by_id(i + 0x4C0048, 0);
            }
        }
    }
}
/* localdecomp:end func_003B7390 */
