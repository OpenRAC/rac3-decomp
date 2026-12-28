#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/save_types.h"

/*
 * NTSC-U version of `save_screen_refresh_slots`: new string addresses; the date prints b[1] before
 * b[0] (month/day).
 */
/* localdecomp:start func_U_003B7670 */
extern s32 save_counter_text_us[2];
extern s32 save_screen_text_buffer(u32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 text_get();
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 level_picture_id(s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern char save_row_name_format_us[];
extern char save_row_empty_date_text_us[];
extern char save_row_time_format_us[];
extern char save_row_empty_bolts_text_us[];
extern char save_row_date_format_us[];
extern char save_row_bolts_format_us[];
extern char save_row_counter_format_us[];
extern struct MessageScreenTextIds message_screen_text_ids_us[];
extern SaveSlotListRecord D_00142430_003B7670;

/* Refreshes the text and picture of all four save slots: location name, date, play time as hours
   and minutes (capped at 99:59), bolts (capped at 9999999) and the counter (capped at 99). A slot
   whose level is 0 or less shows as empty. */
void save_screen_refresh_slots_boot_us(void) {
    s32 t, r;
    s32 i;
    s32 state;
    s32 message;
    s32 text;
    s32 hours;
    s32 minutes;
    s32 value;

    for (i = 0; i < 4; i++) {
        gui_element_set_colour_by_id(i + 0x4C0008, 0x80808080);
        state = D_00142430_003B7670.slots[i].state;
        if (state <= 0) {
            s32 text = save_screen_text_buffer(0) + i * 0x20;
            libc_sprintf((char *)text, save_row_name_format_us, text_get(0x238));
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_row_empty_date_text_us);
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_row_time_format_us, 0, 0);
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_row_empty_bolts_text_us);
            gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
            gui_element_set_visible_by_id(i + 0x4C0040, 1);
            gui_element_set_visible_by_id(i + 0x4C0044, 0);
        } else {
            if ((u32)(state - 1) < 2 || state == 4 || state == 8 || state == 27 || state == 28 ||
                state == 9 || state == 29 || state == 5 || state == 13 || state == 23 ||
                state == 10 || state == 18 || state == 14) {
                if (state > 0) {
                    message = message_screen_text_ids_us[state % 60].unk_04;
                } else {
                    message = message_screen_text_ids_us[1].unk_04;
                }
            } else {
                if (state > 0) {
                    message = message_screen_text_ids_us[state % 60].unk_00;
                } else {
                    message = message_screen_text_ids_us[1].unk_00;
                }
            }
            text = text_get(message);
            libc_sprintf((char *)(save_screen_text_buffer(0) + i * 0x20), save_row_name_format_us, text);
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_row_date_format_us,
                          D_00142430_003B7670.slots[i].b[ASIA_OR(2, 1)], D_00142430_003B7670.slots[i].b[ASIA_OR(1, 0)],
                          D_00142430_003B7670.slots[i].b[ASIA_OR(0, 2)]);
            t = D_00142430_003B7670.slots[i].time;
            hours = t / 216000;
            minutes = t / 3600 - hours * 60;
            if (hours >= 100) {
                hours = 99;
                minutes = 59;
            }
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_row_time_format_us, hours, minutes);
            value = D_00142430_003B7670.slots[i].score;
            if (value > 9999999) {
                value = 9999999;
            }
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_row_bolts_format_us, value);
            r = level_picture_id(state);
            if (r <= 0) {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
                gui_element_set_visible_by_id(i + 0x4C0040, 1);
            } else {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, r);
                gui_element_set_visible_by_id(i + 0x4C0040, 0);
            }
            value = D_00142430_003B7670.slots[i].count;
            if (value >= 100) {
                value = 99;
            }
            if (value != 0) {
                gui_element_set_visible_by_id(i + 0x4C0044, 1);
                gui_element_set_visible_by_id(i + 0x4C0048, 1);
                libc_sprintf((char *)&save_counter_text_us[i], save_row_counter_format_us, value);
            } else {
                gui_element_set_visible_by_id(i + 0x4C0044, 0);
                gui_element_set_visible_by_id(i + 0x4C0048, 0);
            }
        }
    }
}
/* localdecomp:end func_U_003B7670 */
