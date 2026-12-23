#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/24_insomniac_museum/gameplay/museum_choice_terminal_update.h"

typedef struct {
    u8 f[28];
} V7;

/* localdecomp:start func_L24_003CB5A8 */
extern u8 hero_position[];
extern s16 D_001A4DC0[];
extern u8 *hero_pad;
extern u8 museum_choice_label_format[];
__asm__(".extern D_L24_001E1B30, 8");
__asm__(".extern D_L24_001E1B70, 8");
extern u8 museum_choice_label_first[8];
extern u8 museum_choice_label_second[8];
extern f32 vec_distance_xy(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *popup_menu_spawn(u8 *);
extern void popup_menu_add_item(u8 *, void *, s32, s32);
extern s32 text_get(s32);
extern s32 libc_sprintf();
extern void level_visit_start(s32);

/* A terminal: near it, triangle opens a two-item choice menu; once the menu closes, choice 0 or
   1 calls `level_visit_start` with 0x1E or 0x24. */
void museum_choice_terminal_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 destination;
    switch (moby[0x20]) {
    case 0:
        pvars[1] = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(moby + 0x10, hero_position) <= 2.5f) {
            message_slot_show(0, 0xD, 0x169F, 1, 0, 0, 0);
            if (*(u32 *)(hero_pad + 0x1A4) & 0x10) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        D_001A4DC0[0] = 5;
        if (moby_state_entered(moby) != 0) {
            pvars[1] = -1;
            pvars[0] = (s32)popup_menu_spawn(moby);
            libc_sprintf(museum_choice_label_first, museum_choice_label_format, text_get(0x16A1));
            libc_sprintf(museum_choice_label_second, museum_choice_label_format, text_get(0x16A3));
            popup_menu_add_item((u8 *)pvars[0], &pvars[1], (s32)museum_choice_label_first, 4);
            popup_menu_add_item((u8 *)pvars[0], &pvars[1], (s32)museum_choice_label_second, 4);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        if (pvars[0] != 0 && *(s16 *)(pvars[0] + 0xAA) == 0x1F13 && *(u8 *)(pvars[0] + 0x20) != 0xFE && *(u8 *)(pvars[0] + 0x20) != 0xFD) {
            break;
        }
        if (pvars[1] == 0) {
            destination = 0x1E;
        } else if (pvars[1] == 1) {
            destination = 0x24;
        } else {
            goto other;
        }
        level_visit_start(destination);
        moby_set_state(moby, 1, -1);
        break;
    other:
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_003CB5A8 */

/* localdecomp:start func_L24_003CB7C0 */
typedef struct {
    s32 cursor;
    s32 count;
    s32 scroll;
} PopupMenu;
extern s16 D_001A4DC0[];
extern s32 D_L24_001DF2B8;
extern u8 *hero_pad;
extern void *popup_menu_row_values[];
extern void moby_remove(void *);
extern void int_approach(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void popup_menu_draw(char *);

/* Update of the pop-up menu: up and down move the cursor and scroll the list, cross stores the
   chosen row's index in that row's variable and closes, triangle or square stores -1 and closes.
   Queues the menu for drawing. */
void popup_menu_update(u8 *moby) {
    PopupMenu *menu = *(PopupMenu **)(moby + 0x68);
    u32 pressed;
    D_L24_001DF2B8 = 1;
    D_001A4DC0[0] = 5;
    if (*(unsigned long *)(hero_pad + 0x1A0) & 0x9000000000UL) {
        *(s32 *)popup_menu_row_values[menu->cursor] = -1;
        moby_remove(moby);
        return;
    }
    pressed = *(u32 *)(hero_pad + 0x1A4);
    if (pressed & 0x4000) {
        int_approach(menu, menu->count - 1, 1);
        if (menu->scroll < menu->cursor - 0xF) {
            menu->scroll++;
        }
    } else if ((pressed & 0x1000) == 0) {
        if ((pressed & 0x40) != 0) {
            *(s32 *)popup_menu_row_values[menu->cursor] = menu->cursor;
            moby_remove(moby);
            return;
        }
    } else {
        int_approach(menu, 0, 1);
        if (menu->cursor < menu->scroll) {
            menu->scroll--;
        }
    }
    draw_callback2_add(popup_menu_draw, moby);
}
/* localdecomp:end func_L24_003CB7C0 */

/* localdecomp:start func_L24_003CB900 */
typedef int u128_t __attribute__((mode(TI)));
extern void *popup_menu_row_values[];
extern s32 popup_menu_row_labels[];
extern u8 popup_menu_row_types[8];
extern u8 *moby_spawn(s32, s32);

/* Spawns the pop-up menu moby (class 0x1F13) at the caller, empties the 64-row item table and
   returns the menu, or 0. */
u8 *popup_menu_spawn(u8 *owner) {
    u8 *menu = moby_spawn(0x1F13, 0x80);
    s32 i;
    u128_t pos;
    if (menu != 0) {
        pos = *(u128_t *)(owner + 0x10);
        *(u8 **)(menu + 0xB8) = owner;
        *(u128_t *)(menu + 0x10) = pos;
        menu[0x30] = 0xFF;
        for (i = 0; i < 0x40; i++) {
            popup_menu_row_values[i] = 0;
            popup_menu_row_labels[i] = 0;
            popup_menu_row_types[i] = 0;
        }
    }
    return menu;
}
/* localdecomp:end func_L24_003CB900 */

/* localdecomp:start func_L24_003CB990 */
extern void *popup_menu_row_values[];
extern s32 popup_menu_row_labels[];
extern u8 popup_menu_row_types[8];

/* Adds a row to the pop-up menu in the first free slot: the variable it edits, its label and its
   value type. */
void popup_menu_add_item(u8 *menu_moby, void *value, s32 label, s32 type) {
    s32 *menu = *(s32 **)(menu_moby + 0x68);
    s32 i;
    for (i = 0; i < 0x40; i++) {
        if (popup_menu_row_values[i] == 0) {
            popup_menu_row_values[i] = value;
            popup_menu_row_labels[i] = label;
            popup_menu_row_types[i] = type;
            menu[1]++;
            break;
        }
    }
}
/* localdecomp:end func_L24_003CB990 */

/* localdecomp:start func_L24_003CBA10 */
extern void packet_set_gs_register(s32, unsigned long);
extern void func_L01_00421738(s32, s32, s32, s32, s32, s32);
extern s32 text_get(s32);
extern void draw_text_at(s32, s32, long, s32, s32);
extern s32 libc_sprintf();
extern s32 func_129A18(f32);

__asm__(".extern D_L24_001DEAD8, 4");
__asm__(".extern D_L24_001DEAE8, 4");
__asm__(".extern D_L24_001DEAEC, 4");
__asm__(".extern D_L24_001DEAF0, 4");
__asm__(".extern D_L24_001DEAF4, 4");
__asm__(".extern D_L24_001DEB04, 4");
extern s32 popup_menu_box_left;
extern s32 popup_menu_row_height;
extern s32 popup_menu_value_x;
extern s32 popup_menu_label_x;
extern s32 popup_menu_rows_top;
extern s32 popup_menu_box_color;
extern s32 popup_menu_box_top;
extern s32 popup_menu_box_right;
extern s32 popup_menu_text_color;
extern char popup_menu_label_format[];
extern char popup_menu_cursor_text[];
extern char popup_menu_int_format[];
extern char popup_menu_float_format[];
extern char popup_menu_triple_format[];
extern u8 popup_menu_row_types[];
extern void *popup_menu_row_values[];
extern s32 popup_menu_row_labels[];

/* Draw callback for the pop-up menu: the background box, title, up to 16 visible rows with their
   labels and current values (formatted by row type), and the cursor mark. */
void popup_menu_draw(char *moby) {
    char line[256];
    int *menu;
    int i, shown;
    menu = *(int **)(moby + 0x68);
    shown = 0;
    packet_set_gs_register(0x42, 0x8000000044UL);
    func_L01_00421738(popup_menu_box_left, popup_menu_box_top, popup_menu_box_right, popup_menu_box_top + popup_menu_row_height * (menu[1] < 17 ? menu[1] : 16), popup_menu_box_color, 0);
    draw_text_at(popup_menu_value_x, 8, popup_menu_text_color, text_get(0x10AA), -1);
    for (i = 0; i < 0x40 - menu[2] && shown < menu[1] && shown < 16; i++) {
        if (popup_menu_row_values[i + menu[2]]) {
            shown++;
            if (popup_menu_row_labels[i]) {
                libc_sprintf(line, popup_menu_label_format, popup_menu_row_labels[i + menu[2]]);
                draw_text_at(popup_menu_label_x, popup_menu_rows_top + i * popup_menu_row_height, popup_menu_text_color, (s32)line, -1);
            }
            if (menu[0] == i + menu[2]) {
                libc_sprintf(line, popup_menu_cursor_text);
                draw_text_at(popup_menu_label_x - 16, popup_menu_rows_top + i * popup_menu_row_height, 0x80008000UL, (s32)line, -1);
            }
            switch (popup_menu_row_types[i + menu[2]]) {
            case 0:
                libc_sprintf(line, popup_menu_int_format, *(int *)popup_menu_row_values[i + menu[2]]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 1:
                libc_sprintf(line, popup_menu_float_format, func_129A18(*(f32 *)popup_menu_row_values[i + menu[2]]));
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 2:
                libc_sprintf(line, popup_menu_int_format, *(u8 *)popup_menu_row_values[i + menu[2]]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 3:
                libc_sprintf(line, popup_menu_int_format, *(s16 *)popup_menu_row_values[i + menu[2]]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 5: {
                u32 *p = (u32 *)popup_menu_row_values[i + menu[2]];
                libc_sprintf(line, popup_menu_triple_format, *p >> 16, ((u8 *)p)[1], *p & 0xFF);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            }
            case 4:
            default:
                break;
            }
        } else if (popup_menu_row_labels[i]) {
            shown++;
            libc_sprintf(line, popup_menu_label_format, popup_menu_row_labels[i + menu[2]]);
            draw_text_at(popup_menu_label_x, popup_menu_rows_top + i * popup_menu_row_height, popup_menu_text_color, (s32)line, -1);
        }
    }
}
/* localdecomp:end func_L24_003CBA10 */

/* localdecomp:start func_L24_003CBDC8 */
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern f32 vec_distance(void *, void *);
extern f32 hero_position_short[];

/* Removes itself at once if already triggered at start; later, when triggered, adds its first
   pvar word to the word at 0x142660 (the bolt count) and removes itself. */
void award_bolts_on_trigger(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 *g;

    if (moby[0x20] == 0) {
        if (moby_is_triggered(moby) > 0) {
            moby_remove(moby);
        } else {
            moby_set_state(moby, 1, -1);
        }
    } else {
        if (moby_is_triggered(moby) > 0) {
            vec_distance(moby + 0x10, hero_position_short);
            g = (s32 *)0x140000;
            g[0x998] = g[0x998] + *pvars;
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L24_003CBDC8 */

/* localdecomp:start func_L24_003CBE68 */
typedef struct {
    s32 variant;
    f32 bob_phase;
    f32 bob_offset;
    f32 base_z;
    u8 *child;
    s32 colour;
    s32 half_colour;
    s32 f1C;
} MuseumInfoItemVars;

extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void rand_seed_set(u32);
extern s32 rand_below(s32);
extern void draw_callback_add(void *, void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 PulseColor(s32, s32, f32);
extern void moby_update_bounds(void *);
extern void museum_info_panel_draw(u8 *);
extern u8 hero[];
extern u8 *hero_ground_moby __attribute__((section(".data")));
extern s32 museum_info_item_colors[2];
__asm__(".extern D_L24_001DEB38, 8");
extern s32 D_001DEB40_sda[2];
__asm__(".extern D_001DEB40_sda, 8");
extern s32 museum_info_item_color_indices[2];
__asm__(".extern D_L24_001DEB48, 8");
extern f32 museum_info_item_bob_amplitude;
__asm__(".extern D_L24_001DEB4C, 4");
extern f32 museum_info_item_bob_step_degrees;
__asm__(".extern D_L24_001DEB50, 4");
extern s32 frame_counter;

/* Update of a floating, bobbing display item: picks its model variant and color at start; while
   the hero stands on its child moby it offers a prompt, and triangle shows that variant's text
   panel until triangle is pressed again. */
void museum_info_item_update(u8 *moby) {
    MuseumInfoItemVars *pvars = *(MuseumInfoItemVars **)(moby + 0x68);
    s32 *colour_ptr;
    s32 n;
    s32 half_r;
    s32 half_g;
    s32 half_b;
    s32 half_a;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (pvars->f1C != 0) {
            u8 *o = moby_spawn(0x19E0, 0x80);
            pvars->child = o;
            if (o != 0) {
                *(u16 *)(o + 0x34) |= 0x10;
                moby_follow_parent(pvars->child, moby);
                pvars->child[0x21] = moby[0x21];
            }
        }
        *(f32 *)(moby + 0x18) += rand_range(0.0f, 0.5f) * 2.0f + 3.0f;
        *(f32 *)(moby + 0xF8) += rand_int(0, 90) * 0.017453292f;
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        pvars->base_z = *(f32 *)(moby + 0x18);
        if (pvars->variant != 0) {
            rand_seed_set(*(volatile u32 *)0x10000800); /* T0_COUNT */
            pvars->variant = rand_below(1);
            pvars->f1C = 0;
        }
        *(u16 *)(moby + 0x7C) = 1 << museum_info_item_color_indices[pvars->variant];
        pvars->colour = museum_info_item_colors[museum_info_item_color_indices[pvars->variant]];
        colour_ptr = &museum_info_item_colors[museum_info_item_color_indices[pvars->variant]];
        {
            s32 g = ((u8 *)colour_ptr)[1];
            u32 w = *colour_ptr;
            s32 b = ((u8 *)colour_ptr)[2];
            half_g = g >> 1;
            half_b = b >> 1;
            half_a = w >> 25;
            half_r = (s32)(w & 0xFF) >> 1;
            pvars->half_colour = (half_a << 24) | (half_b << 16) | (half_g << 8) | half_r;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->f1C != 0 && pvars->child != 0 && hero_ground_moby != 0 && hero_ground_moby == pvars->child &&
            D_001DEB40_sda[pvars->variant] != 0) {
            message_slot_show(0, 0xD, 0x16FF, 1, 0, 0, 0);
            if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        hero[0x25ED] = 1;
        *(s16 *)(hero + 0x1E0) = 5;
        draw_callback_add(museum_info_panel_draw, moby);
        if ((*(s32 *)(hero_pad + 0x1A4) & 0x10) || *(u16 *)(moby + 0x96) >= 600) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby_bob(moby, &pvars->bob_phase, &pvars->bob_offset, museum_info_item_bob_amplitude, museum_info_item_bob_step_degrees * 0.017453292f * 0.020000001f, pvars->base_z);
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.017453292f);
    *(u16 *)(moby + 0x96) = 0;
    if (moby[0x31] != 0) {
        n = 100;
        *(s32 *)(moby + 0x78) = PulseColor(pvars->colour, pvars->half_colour, (f32)(frame_counter % n) * 6.2831855f / (f32)n - 3.1415927f);
        if (pvars->child != 0) {
            *(s32 *)(pvars->child + 0x78) = *(s32 *)(moby + 0x78);
            moby_update_bounds(pvars->child);
        }
    }
    (*(u16 *)(moby + 0x96))++;
}
/* localdecomp:end func_L24_003CBE68 */

/* localdecomp:start func_L24_003CC248 */
extern u8 museum_info_item_text_box[];
extern s32 D_001DEB40_sda[2];
__asm__(".extern D_001DEB40_sda, 8");
extern s32 text_get(s32);
extern void gui_draw_framed_message(void *, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void font_textures_invalidate(void);

/* Draw callback: draws the display item's text for its variant in a text box. */
void museum_info_panel_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V7 box;
    s32 text;
    box = *(V7 *)museum_info_item_text_box;
    text = text_get(D_001DEB40_sda[*(s32 *)pvars]);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
    font_textures_invalidate();
}
/* localdecomp:end func_L24_003CC248 */
