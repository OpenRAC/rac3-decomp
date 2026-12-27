#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/tweak_menu_update.h"
#include "pvars/shared_particles.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_003487D8 */
extern s32 D_L03_001DF6B8;
extern u16 D_001A4DC0[];
extern u8 tweak_menu_item_types[];
extern s32 *tweak_menu_item_values[];
extern s32 tweak_menu_item_limits[][2];
extern struct Pad *hero_pad;
extern void moby_remove(struct Moby *);
extern void int_approach(struct TweakMenuVars *, s32, s32);
extern void draw_callback2_add(void (*)(void), struct Moby *);
extern void tweak_menu_draw();

/* Updates the museum's tweak menu: up and down move the selection and scroll, left and right
   change the selected value within its limits (faster with a shoulder button held), and Triangle
   or Square closes it. The pvars hold the selected row, the row count and the first row shown. */
void tweak_menu_update(struct Moby *moby) {
    struct TweakMenuVars *menu = moby->pvar;
    s32 step = 0;
    D_L03_001DF6B8 = 1;
    D_001A4DC0[0] = 5;
    if (*(unsigned long *)&hero_pad->held & 0x9000000000UL) {
        moby_remove(moby);
        return;
    }
    if (hero_pad->pressed & 0x4000) {
        int_approach(menu, menu->unk_04 - 1, 1);
        if (menu->timer < menu->unk_00 - 15) menu->timer++;
    } else if (hero_pad->pressed & 0x1000) {
        int_approach(menu, 0, 1);
        if (menu->unk_00 < menu->timer) menu->timer--;
    } else if (hero_pad->held & 0x2000) {
        step = (hero_pad->held & 15) ? 5 : 1;
    } else if (hero_pad->held & 0x8000) {
        step = (hero_pad->held & 15) ? -5 : -1;
    }
    /* A change is accepted at most once every 5 frames. */
    if (step && moby->state_time >= 5) {
        moby->state_time = 0;
        switch (tweak_menu_item_types[menu->unk_00]) {
        case 0: {
            s32 new_value = *tweak_menu_item_values[menu->unk_00];
            new_value += step;
            if (new_value > tweak_menu_item_limits[menu->unk_00][1]) new_value = tweak_menu_item_limits[menu->unk_00][1];
            else if (new_value < tweak_menu_item_limits[menu->unk_00][0]) new_value = tweak_menu_item_limits[menu->unk_00][0];
            *tweak_menu_item_values[menu->unk_00] = new_value;
            break;
        }
        case 1: {
            f32 new_value = *(f32 *)tweak_menu_item_values[menu->unk_00] + step * 0.01f;
            if (new_value > tweak_menu_item_limits[menu->unk_00][1]) new_value = tweak_menu_item_limits[menu->unk_00][1];
            else if (new_value < tweak_menu_item_limits[menu->unk_00][0]) new_value = tweak_menu_item_limits[menu->unk_00][0];
            *(f32 *)tweak_menu_item_values[menu->unk_00] = new_value;
            break;
        }
        case 2: {
            u8 new_value = *(u8 *)tweak_menu_item_values[menu->unk_00];
            new_value += step;
            if (new_value > tweak_menu_item_limits[menu->unk_00][1]) new_value = tweak_menu_item_limits[menu->unk_00][1];
            else if (new_value < tweak_menu_item_limits[menu->unk_00][0]) new_value = tweak_menu_item_limits[menu->unk_00][0];
            *(u8 *)tweak_menu_item_values[menu->unk_00] = new_value;
            break;
        }
        case 3: {
            s16 new_value = *(s16 *)tweak_menu_item_values[menu->unk_00];
            new_value += step;
            if (new_value > tweak_menu_item_limits[menu->unk_00][1]) new_value = tweak_menu_item_limits[menu->unk_00][1];
            else if (new_value < tweak_menu_item_limits[menu->unk_00][0]) new_value = tweak_menu_item_limits[menu->unk_00][0];
            *(s16 *)tweak_menu_item_values[menu->unk_00] = new_value;
            break;
        }
        }
    }
    draw_callback2_add(tweak_menu_draw, moby);
    (moby->state_time)++;
}
/* localdecomp:end func_L03_003487D8 */

/* localdecomp:start func_L03_00348B88 */
extern s32 tweak_menu_item_labels[];
extern u8 tweak_menu_item_types_00348B88;
__asm__(".extern D_L03_001E13C8_00348B88, 64");
extern struct TweakMenuCreateRecord *moby_spawn(s32, s32);
/* Spawns the tweak menu moby at the owner's position and empties its 64 entries. Returns it, or
   0 if no moby is free. */
struct TweakMenuCreateRecord *tweak_menu_create(struct Moby *owner) {
    struct TweakMenuCreateRecord *menu = moby_spawn(0x118A, 0x80);
    s32 i;
    if (menu != 0) {
        menu->position = owner->position;
        menu->owner = owner;
        menu->unk_30 = 0xFF;
        for (i = 0; i < 64; i++) {
            tweak_menu_item_values[i] = 0;
            tweak_menu_item_labels[i] = 0;
            (&tweak_menu_item_types_00348B88)[i] = 0;
        }
    }
    return menu;
}
/* localdecomp:end func_L03_00348B88 */

/* localdecomp:start func_L03_00348C18 */
extern u8 tweak_menu_item_types_00348C18[] __attribute__((section(".sdata")));
/* from rac2-decomp's func_L30_00413528 */
void MuseumTweakMenuAddItem(struct Moby *menu, struct MuseumFlameExhibitVars *value, void *label, s32 type, s32 min_value, s32 max_value) {
    s32 *pvars = menu->pvar;
    s32 i;
    for (i = 0; i < 64; i++) {
        if (tweak_menu_item_values[i] == 0) {
            tweak_menu_item_values[i] = value;
            tweak_menu_item_labels[i] = (s32)label;
            tweak_menu_item_types_00348C18[i] = type;
            tweak_menu_item_limits[i][0] = min_value;
            tweak_menu_item_limits[i][1] = max_value;
            pvars[1]++;
            return;
        }
    }
}
/* localdecomp:end func_L03_00348C18 */

/* localdecomp:start func_L03_00348C90 */
extern void packet_set_gs_register(s32, long);
extern s32 text_get(s32);
extern void append_screen_rect_packet(s32, s32, s32, s32, s32, s32);
extern void draw_text_at(s32, s32, unsigned long, s32, s32);
extern void libc_sprintf(char *, char *, ...);
extern long func_129A18(f32);

__asm__(".extern D_L03_001DD568, 4");
__asm__(".extern D_L03_001DD578, 4");
__asm__(".extern D_L03_001DD57C, 4");
__asm__(".extern D_L03_001DD580, 4");
__asm__(".extern D_L03_001DD584, 4");
__asm__(".extern D_L03_001DD594, 4");
extern s32 tweak_menu_left;
extern s32 tweak_menu_top;
extern s32 tweak_menu_right;
extern s32 tweak_menu_row_height;
extern s32 tweak_menu_value_x;
extern s32 tweak_menu_label_x;
extern s32 tweak_menu_first_row_y;
extern s32 tweak_menu_text_color;
extern s32 tweak_menu_background_color;
extern char tweak_menu_label_format[];
extern char tweak_menu_cursor_text[];
extern char tweak_menu_int_format[];
extern char tweak_menu_float_format[];

/* Draw callback for the tweak menu: the background, the title, and up to 16 rows from the scroll
   position, each with its label, a marker on the selected row and the current value. */
void tweak_menu_draw(struct Moby *moby) {
    char text[256];
    s32 i = 0, rows_drawn = 0;
    struct TweakMenuVars *menu = moby->pvar;
    packet_set_gs_register(0x42, 0x8000000044LL);
    append_screen_rect_packet(tweak_menu_left, tweak_menu_top, tweak_menu_right, tweak_menu_top + tweak_menu_row_height * (menu->unk_04 < 17 ? menu->unk_04 : 16), tweak_menu_background_color, 0);
    draw_text_at(2, 8, tweak_menu_text_color, text_get(0x1EBE), -1);
    for (; i < 64 - menu->timer && rows_drawn < menu->unk_04 && rows_drawn < 16; i++) {
        if (!tweak_menu_item_values[i + menu->timer]) continue;
        rows_drawn++;
        if (tweak_menu_item_labels[i]) {
            libc_sprintf(text, tweak_menu_label_format, tweak_menu_item_labels[i + menu->timer]);
            draw_text_at(tweak_menu_label_x, tweak_menu_first_row_y + i * tweak_menu_row_height, tweak_menu_text_color, (s32)text, -1);
        }
        if (menu->unk_00 == i + menu->timer) {
            libc_sprintf(text, tweak_menu_cursor_text);
            draw_text_at(tweak_menu_label_x - 16, tweak_menu_first_row_y + i * tweak_menu_row_height, 0x80008000UL, (s32)text, -1);
        }
        switch (tweak_menu_item_types[i + menu->timer]) {
        case 0:
            libc_sprintf(text, tweak_menu_int_format, *tweak_menu_item_values[i + menu->timer]);
            draw_text_at(tweak_menu_value_x, tweak_menu_first_row_y + i * tweak_menu_row_height, 0x80008080UL, (s32)text, -1);
            break;
        case 1:
            libc_sprintf(text, tweak_menu_float_format, func_129A18(*(f32 *)tweak_menu_item_values[i + menu->timer]));
            draw_text_at(tweak_menu_value_x, tweak_menu_first_row_y + i * tweak_menu_row_height, 0x80008080UL, (s32)text, -1);
            break;
        case 2:
            libc_sprintf(text, tweak_menu_int_format, *(u8 *)tweak_menu_item_values[i + menu->timer]);
            draw_text_at(tweak_menu_value_x, tweak_menu_first_row_y + i * tweak_menu_row_height, 0x80008080UL, (s32)text, -1);
            break;
        case 3:
            libc_sprintf(text, tweak_menu_int_format, *(s16 *)tweak_menu_item_values[i + menu->timer]);
            draw_text_at(tweak_menu_value_x, tweak_menu_first_row_y + i * tweak_menu_row_height, 0x80008080UL, (s32)text, -1);
            break;
        case 4:
            break;
        }
    }
}
/* localdecomp:end func_L03_00348C90 */
