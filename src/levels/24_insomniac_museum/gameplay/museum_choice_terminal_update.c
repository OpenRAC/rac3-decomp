#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/24_insomniac_museum/gameplay/museum_choice_terminal_update.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"

typedef struct {
    u8 f[28];
} V7;

/* localdecomp:start func_L24_003CB5A8 */
extern u8 hero_position[];
extern s16 D_001A4DC0[];
extern struct Pad *hero_pad;
extern u8 museum_choice_label_format[];
__asm__(".extern D_L24_001E1B30, 8");
__asm__(".extern D_L24_001E1B70, 8");
extern u8 museum_choice_label_first[8];
extern u8 museum_choice_label_second[8];
extern f32 vec_distance_xy(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern struct PopupMenuRecord *popup_menu_spawn(struct Moby *);
extern void popup_menu_add_item(struct Moby *, void *, s32, s32);
extern s32 text_get(s32);
extern s32 libc_sprintf();
extern void level_visit_start(s32);

/* A terminal: near it, triangle opens a two-item choice menu; once the menu closes, choice 0 or
   1 calls `level_visit_start` with 0x1E or 0x24. */
void museum_choice_terminal_update(struct Moby *moby) {
    struct MuseumChoiceTerminalVars *pvars = moby->pvar;
    s32 destination;
    switch (moby->state) {
    case 0:
        pvars->unk_04 = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(&moby->position, hero_position) <= 2.5f) {
            message_slot_show(0, 0xD, 0x169F, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        D_001A4DC0[0] = 5;
        if (moby_state_entered(moby) != 0) {
            pvars->unk_04 = -1;
            pvars->menu_moby = (s32)popup_menu_spawn(moby);
            libc_sprintf(museum_choice_label_first, museum_choice_label_format, text_get(0x16A1));
            libc_sprintf(museum_choice_label_second, museum_choice_label_format, text_get(0x16A3));
            popup_menu_add_item(pvars->menu_moby, &pvars->unk_04, (s32)museum_choice_label_first, 4);
            popup_menu_add_item(pvars->menu_moby, &pvars->unk_04, (s32)museum_choice_label_second, 4);
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        if (pvars->menu_moby != 0 && ((struct Moby *)pvars->menu_moby)->oclass == 0x1F13 && ((struct Moby *)pvars->menu_moby)->state != 0xFE && ((struct Moby *)pvars->menu_moby)->state != 0xFD) {
            break;
        }
        if (pvars->unk_04 == 0) {
            destination = 0x1E;
        } else if (pvars->unk_04 == 1) {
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
extern s32 D_L24_001DF2B8;
extern void *popup_menu_row_values[];
extern void moby_remove(void *);
extern void int_approach(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void popup_menu_draw(struct Moby *);

/* Update of the pop-up menu: up and down move the cursor and scroll the list, cross stores the
   chosen row's index in that row's variable and closes, triangle or square stores -1 and closes.
   Queues the menu for drawing. */
void popup_menu_update(struct Moby *moby) {
    struct PopupMenuVars *menu = moby->pvar;
    u32 pressed;
    D_L24_001DF2B8 = 1;
    D_001A4DC0[0] = 5;
    if (*(unsigned long *)&hero_pad->held & 0x9000000000UL) {
        *(s32 *)popup_menu_row_values[menu->cursor] = -1;
        moby_remove(moby);
        return;
    }
    pressed = hero_pad->pressed;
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
extern s32 popup_menu_row_labels[];
extern u8 popup_menu_row_types[8];
extern struct Moby *moby_spawn(s32, s32);

/* Spawns the pop-up menu moby (class 0x1F13) at the caller, empties the 64-row item table and
   returns the menu, or 0. */
struct PopupMenuRecord *popup_menu_spawn(struct Moby *owner) {
    struct Moby *menu = moby_spawn(0x1F13, 0x80);
    s32 i;
    vu0_q pos;
    if (menu != 0) {
        pos = *(vu0_q *)&owner->position;
        menu->parent = owner;
        *(vu0_q *)&menu->position = pos;
        menu->update_dist = 0xFF;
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

/* Adds a row to the pop-up menu in the first free slot: the variable it edits, its label and its
   value type. */
void popup_menu_add_item(struct Moby *menu_moby, void *value, s32 label, s32 type) {
    s32 *menu = menu_moby->pvar;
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
extern void append_screen_rect_packet(s32, s32, s32, s32, s32, s32);
extern void draw_text_at(s32, s32, long, s32, s32);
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

/* Draw callback for the pop-up menu: the background box, title, up to 16 visible rows with their
   labels and current values (formatted by row type), and the cursor mark. */
void popup_menu_draw(struct Moby *moby) {
    char line[256];
    struct PopupMenuVars *menu;
    int i, shown;
    menu = moby->pvar;
    shown = 0;
    packet_set_gs_register(0x42, 0x8000000044UL);
    append_screen_rect_packet(popup_menu_box_left, popup_menu_box_top, popup_menu_box_right, popup_menu_box_top + popup_menu_row_height * (menu->count < 17 ? menu->count : 16), popup_menu_box_color, 0);
    draw_text_at(popup_menu_value_x, 8, popup_menu_text_color, text_get(0x10AA), -1);
    for (i = 0; i < 0x40 - menu->scroll && shown < menu->count && shown < 16; i++) {
        if (popup_menu_row_values[i + menu->scroll]) {
            shown++;
            if (popup_menu_row_labels[i]) {
                libc_sprintf(line, popup_menu_label_format, popup_menu_row_labels[i + menu->scroll]);
                draw_text_at(popup_menu_label_x, popup_menu_rows_top + i * popup_menu_row_height, popup_menu_text_color, (s32)line, -1);
            }
            if (menu->cursor == i + menu->scroll) {
                libc_sprintf(line, popup_menu_cursor_text);
                draw_text_at(popup_menu_label_x - 16, popup_menu_rows_top + i * popup_menu_row_height, 0x80008000UL, (s32)line, -1);
            }
            switch (popup_menu_row_types[i + menu->scroll]) {
            case 0:
                libc_sprintf(line, popup_menu_int_format, *(int *)popup_menu_row_values[i + menu->scroll]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 1:
                libc_sprintf(line, popup_menu_float_format, func_129A18(*(f32 *)popup_menu_row_values[i + menu->scroll]));
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 2:
                libc_sprintf(line, popup_menu_int_format, *(u8 *)popup_menu_row_values[i + menu->scroll]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 3:
                libc_sprintf(line, popup_menu_int_format, *(s16 *)popup_menu_row_values[i + menu->scroll]);
                draw_text_at(popup_menu_value_x, popup_menu_rows_top + i * popup_menu_row_height, 0x80008080UL, (s32)line, -1);
                break;
            case 5: {
                u32 *p = popup_menu_row_values[i + menu->scroll];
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
            libc_sprintf(line, popup_menu_label_format, popup_menu_row_labels[i + menu->scroll]);
            draw_text_at(popup_menu_label_x, popup_menu_rows_top + i * popup_menu_row_height, popup_menu_text_color, (s32)line, -1);
        }
    }
}
/* localdecomp:end func_L24_003CBA10 */

/* localdecomp:start func_L24_003CBDC8 */
extern s32 moby_is_triggered(void *);
extern f32 vec_distance(void *, void *);
extern f32 hero_position_short[];

/* Removes itself at once if already triggered at start; later, when triggered, adds its first
   pvar word to the word at 0x142660 (the bolt count) and removes itself. */
void award_bolts_on_trigger(struct Moby *moby) {
    struct AwardBoltsOnTriggerVars *pvars = moby->pvar;
    s32 *g;

    if (moby->state == 0) {
        if (moby_is_triggered(moby) > 0) {
            moby_remove(moby);
        } else {
            moby_set_state(moby, 1, -1);
        }
    } else {
        if (moby_is_triggered(moby) > 0) {
            vec_distance(&moby->position, hero_position_short);
            g = (s32 *)0x140000;
            g[ASIA_OR(0x978, 0x998)] = g[ASIA_OR(0x978, 0x998)] + pvars->unk_00;
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L24_003CBDC8 */

/* localdecomp:start func_L24_003CBE68 */

extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_follow_parent(u8 *, struct Moby *);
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
extern void museum_info_panel_draw(struct Moby *);
extern struct Hero hero;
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
void museum_info_item_update(struct Moby *moby) {
    struct MuseumInfoVars *pvars = moby->pvar;
    s32 *colour_ptr;
    s32 n;
    s32 half_r;
    s32 half_g;
    s32 half_b;
    s32 half_a;

    switch (moby->state) {
    case 0:
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        if (pvars->unk_1C != 0) {
            struct Moby *o = moby_spawn(0x19E0, 0x80);
            pvars->child = o;
            if (o != 0) {
                o->mode_flags |= 0x10;
                moby_follow_parent(&pvars->child->bsphere, moby);
                pvars->child->group = moby->group;
            }
        }
        moby->position.z += rand_range(0.0f, 0.5f) * 2.0f + 3.0f;
        moby->rotation.z += rand_int(0, 90) * 0.017453292f;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        pvars->base_z = moby->position.z;
        if (pvars->variant != 0) {
            rand_seed_set(*(volatile u32 *)0x10000800); /* T0_COUNT */
            /* BUG: a random number below 1 is always 0. */
            pvars->variant = rand_below(1);
            pvars->unk_1C = 0;
        }
        moby->bangles = 1 << museum_info_item_color_indices[pvars->variant];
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
        if (pvars->unk_1C != 0 && &pvars->child->bsphere != 0 && hero_ground_moby != 0 && hero_ground_moby == (u8 *)&pvars->child->bsphere &&
            D_001DEB40_sda[pvars->variant] != 0) {
            message_slot_show(0, 0xD, 0x16FF, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        hero.no_firing = 1;
        hero.land_lockout = 5;
        draw_callback_add(museum_info_panel_draw, moby);
        if ((hero_pad->pressed & 0x10) || moby->state_time >= 600) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby_bob(moby, pvars->phase, pvars->offset, museum_info_item_bob_amplitude, museum_info_item_bob_step_degrees * 0.017453292f * 0.020000001f, pvars->base_z);
    moby->rotation.z = angle_add(moby->rotation.z, 0.017453292f);
    moby->state_time = 0;
    if (moby->in_view != 0) {
        n = 100;
        moby->glow_color = PulseColor(pvars->colour, pvars->half_colour, (f32)(frame_counter % n) * 6.2831855f / (f32)n - 3.1415927f);
        if (&pvars->child->bsphere != 0) {
            pvars->child->glow_color = moby->glow_color;
            moby_update_bounds(&pvars->child->bsphere);
        }
    }
    (moby->state_time)++;
}
/* localdecomp:end func_L24_003CBE68 */

/* localdecomp:start func_L24_003CC248 */
extern u8 museum_info_item_text_box[];
__asm__(".extern D_001DEB40_sda, 8");
extern void gui_draw_framed_message(void *, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font_textures_invalidate(void);

/* Draw callback: draws the display item's text for its variant in a text box. */
void museum_info_panel_draw(struct Moby *moby) {
    struct MuseumInfoVars *pvars = moby->pvar;
    V7 box;
    s32 text;
    box = *(V7 *)museum_info_item_text_box;
    text = text_get(D_001DEB40_sda[pvars->variant]);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
    font_textures_invalidate();
}
/* localdecomp:end func_L24_003CC248 */
