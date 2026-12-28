#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/cheats_menu_start.h"
#include "structs/pad.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* declared by functions of L01_0047F220.c, which this file was cut from */
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern s32 pause_list_menu_get(void);

/* a row of the options list `cheats_menu_rows`: `cheats_menu_start` builds it, `cheats_menu_update` updates it
   (was S_00480800 { pad0[4]; type; pad8[4]; enabled; on; padE[6]; w14 } in `cheats_menu_update`) */
typedef struct {
    s32 text_id;        /* label text id */
    s32 type;           /* index into the option values `cheat_option_values` */
    s32 cost;           /* argument of check, printed as the value */
    u8 enabled;         /* set when check accepts the row */
    u8 on;              /* the option's value */
    u8 padE[2];
    s32 (*check)(s32);
    s32 sprite;
} CheatMenuRow;

/* localdecomp:start func_L01_00480170 */
extern ListWidgetDesc cheats_menu_list_desc;
extern CheatMenuRow cheats_menu_rows[];
extern struct DiscToc disc_toc;
extern u8 cheat_option_values[] __attribute__((section(".sdata")));
extern u8 cheat_option_values_snapshot[] __attribute__((section(".sdata")));
extern s32 cheats_menu_list_desc_ready;
extern s32 cheats_menu_image_buffer;
extern f32 D_L01_001D831C;
extern f32 D_L01_001D8320;
extern f32 D_L01_001D8324;
extern f32 D_L01_001D8328;
extern f32 D_L01_001D832C;
extern f32 D_L01_001D8330;
extern f32 D_L01_001D8334;
extern f32 D_L01_001D8338;
extern f32 D_L01_001D833C;
extern f32 D_L01_001D8340;
extern f32 D_L01_001D8344;
extern f32 D_L01_001D8348;
extern f32 D_L01_001D834C;
__asm__(".extern D_L01_001E06A8, 4");
__asm__(".extern D_L01_001D8318, 4");
__asm__(".extern D_L01_001D831C, 4");
__asm__(".extern D_L01_001D8320, 4");
__asm__(".extern D_L01_001D8324, 4");
__asm__(".extern D_L01_001D8328, 4");
__asm__(".extern D_L01_001D832C, 4");
__asm__(".extern D_L01_001D8330, 4");
__asm__(".extern D_L01_001D8334, 4");
__asm__(".extern D_L01_001D8338, 4");
__asm__(".extern D_L01_001D833C, 4");
__asm__(".extern D_L01_001D8340, 4");
__asm__(".extern D_L01_001D8344, 4");
__asm__(".extern D_L01_001D8348, 4");
__asm__(".extern D_L01_001D834C, 4");
extern char cheats_menu_label_format[];
extern char cheats_menu_cost_format[];
extern char cheats_menu_locked_cost_format[];
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_l01_container_create(s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 text_get(s32);
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 mem_set(void *, s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 list_widget_get(s32);
extern s32 list_widget_setup(s32, void *);
#ifdef VERSION_ASIA
extern void list_widget_set_highlight_with_offset(s32, f32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
#else
extern void list_widget_set_highlight(s32, f32, f32, f32, f32, f32, s32);
#endif
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern s32 list_widget_cell(s32, s32, s32);
extern void list_widget_set_row_state(s32, s32, s32);
extern s32 libc_sprintf(char *, ...);
extern void list_widget_set_column_alignment(s32, s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);

/* The options screen's setup; `cheats_menu_update` below is its update (both use `cheats_menu_rows` and
 * `cheat_option_values`). The file starts at 0x00480170 (8-aligned at all 34 places): retail's float constants here
 * are Ps2EeAs li.s (@ps2as), and the other functions of L01_0047FDC0.c do not match under @ps2as.
 * - col0/col1 are set right after the memset, as `width` is in `unlock_menu_list_create` (L01_0049C338.c):
 *   sched1 then loads 0.11/0.89 before 0.45/0.053 and still stores 0x1C/0x20 first, as retail does.
 * - row = &`cheats_menu_rows`[i] serves the call and `cheats_menu_rows`[i] the rest, the same mix as e in
 *   `cheats_menu_update`: retail loads check twice through two addresses, and loop.c then reduces retail's
 *   givs (the row giv for the call and the fields, D+8+24i only for the true arm's arg).
 * - `cheat_option_values` is one name for the lookup and the final copy: gcse makes its address (one la, from
 *   section(".sdata"), docs/build/globals.md) one pseudo for both, global-alloc gives it no register and
 *   reload puts the la before each use, as retail. `cheat_option_values_snapshot` is .sdata for the copy's adjacent lui/addiu. */
void cheats_menu_start(void) {
    f32 col0, col1;
    u32 i;
    s32 enabled_value;
    s32 cell_state;
    s32 n;
    CheatMenuRow *row;

    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008,
                  text_get(0x1C1), 0xD0006, 0xFF, 0xD0007, 0x177, 8.5f);
    gui_l01_container_create(0x520000);
    gui_slot_assign(0x11, 0x520000);
    gui_sprite_create(0x520003, 0x80808080, D_L01_001D831C, D_L01_001D8320, D_L01_001D8324, D_L01_001D8328, 1);
    gui_text_create(0x520004, text_get(0x1C1), 0x8066CCFF, D_L01_001D8344, D_L01_001D8348, 1.0f, 1.0f);
    gui_text_create(0x520005, text_get(0x1BF), 0x8066CCFF, D_L01_001D834C, D_L01_001D8348, 1.0f, 1.0f);
    cheats_menu_image_buffer = (s32)buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), cheats_menu_image_buffer, 0, disc_toc.base_694, (s32)disc_toc.unk_10E0);
    gui_sprite_set_image_loader_by_id(0x520003, (s32)image_loader_get(0));
    gui_container_add(0x520000, 0x520003);
    gui_container_add(0x520000, 0x520004);
    gui_container_add(0x520000, 0x520005);
    if (cheats_menu_list_desc_ready == 0) {
        mem_set(&cheats_menu_list_desc, 0, sizeof(cheats_menu_list_desc));
        col0 = 0.11f;
        col1 = 0.89f;
        cheats_menu_list_desc.parent_id = 0x14;
        cheats_menu_list_desc.row_count = 7;
        cheats_menu_list_desc.visible_rows = 7;
        cheats_menu_list_desc.column_count = 2;
        cheats_menu_list_desc.text_scale = 1.0f;
        cheats_menu_list_desc.list_width = 0.45f;
        cheats_menu_list_desc.row_spacing = ASIA_OR(0.054f, 0.053f);
        cheats_menu_list_desc.column_x[0] = col0;
        cheats_menu_list_desc.column_x[1] = col1;
        cheats_menu_list_desc.unk_34[0] = 0.35f;
        cheats_menu_list_desc.unk_34[1] = 0.35f;
        cheats_menu_list_desc.unk_44[0] = 0.75f;
        cheats_menu_list_desc.unk_44[1] = 0.75f;
        cheats_menu_list_desc_ready = 1;
    }
    pause_menu_text_buffers_clear();
    cheats_menu_list_desc.buffer_size = pause_menu_list_buffer_size();
    cheats_menu_list_desc.cell_buffer = save_screen_text_buffer(0);
    list_widget_setup(list_widget_get(0), &cheats_menu_list_desc);
#ifdef VERSION_ASIA
    list_widget_set_highlight_with_offset(list_widget_get(0), 0.5f, 0.79f, 0.042f, -0.003f, 0.38f, 0.35f, 1);
    list_widget_set_rect(list_widget_get(0), 0.5f, 0.58f, 0.81f, 0.56f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.03f, 0.00666f, 0.01f);
#else
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.79f, 0.045f, 0.38f, 0.35f, 1);
    list_widget_set_rect(list_widget_get(0), 0.5f, 0.58f, 0.81f, 0.56f);
#endif
    for (i = 0; i < 7; i++) {
        row = &cheats_menu_rows[i];
        if (cheats_menu_rows[i].check != 0 && row->check(cheats_menu_rows[i].cost) != 0) {
            libc_sprintf((char *)list_widget_cell(list_widget_get(0), 0, i), cheats_menu_label_format, text_get(cheats_menu_rows[i].text_id));
            if (cheats_menu_rows[i].type == 0x11) {
                libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, i), (char *)text_get(0x16FB));
            } else {
                libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, i), cheats_menu_cost_format, cheats_menu_rows[i].cost);
            }
            cheats_menu_rows[i].enabled = 1;
            enabled_value = cheat_option_values[cheats_menu_rows[i].type] != 0;
            cell_state = enabled_value ? 3 : 0;
            cheats_menu_rows[i].on = enabled_value;
            list_widget_set_row_state(list_widget_get(0), i, cell_state);
        } else {
            libc_sprintf((char *)list_widget_cell(list_widget_get(0), 0, i), cheats_menu_label_format, text_get(0x16CE));
            if (cheats_menu_rows[i].type == 0x11) {
                libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, i), (char *)text_get(0x16CE));
            } else {
                libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, i), cheats_menu_locked_cost_format, cheats_menu_rows[i].cost, text_get(0x1BF));
            }
            cheats_menu_rows[i].enabled = 0;
            cheats_menu_rows[i].on = 0;
            list_widget_set_row_state(list_widget_get(0), i, 1);
        }
    }
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 3, 3);
    gui_outline_create(0x520001, 0x332299DE, D_L01_001D8334, D_L01_001D8338, D_L01_001D833C, D_L01_001D8340, 0.0035f, 0.006f);
    gui_outline_create(0x520002, 0x332299DE, D_L01_001D831C, D_L01_001D832C, D_L01_001D8324, D_L01_001D8330, 0.0035f, 0.006f);
    gui_container_add_two(0x520000, 0x520001, 0x520002);
    {
        u8 *d = cheat_option_values_snapshot;
        u8 *p = cheat_option_values;
        for (n = 18; n != -1; n--) {
            *d++ = *p++;
        }
    }
}
/* localdecomp:end func_L01_00480170 */

/* localdecomp:start func_L01_00480800 */

extern void list_widget_update(s32, s32);
extern s32 list_widget_selected_row(s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void gui_screen_set_stopped(void *);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern struct Pad *hero_pad;
extern u8 cheat_big_clank[] __attribute__((section(".sdata")));
extern u8 cutscene_joint_scale_enabled[] __attribute__((section(".sdata")));
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");

/* Update callback of the options list screen: scrolls the list, shows the selected row's
   picture, toggles an unlocked option on Cross and goes back on Triangle. */
void cheats_menu_update(void *screen) {
    s32 selected;
    CheatMenuRow *e;
    s32 new_value;

    list_widget_update(list_widget_get(0), hero_pad->menu_pressed);
    selected = list_widget_selected_row(list_widget_get(0));
#ifdef VERSION_ASIA
    if ((u32)selected >= 8) {
        selected = 7;
    }

#endif
    if (cheats_menu_rows[selected].enabled) {
        gui_element_set_sprite(0x520003, cheats_menu_rows[selected].sprite);
    } else {
        gui_element_set_sprite(0x520003, 1);
    }
    if (hero_pad->menu_pressed & PAD_CONFIRM) {
        selected = list_widget_selected_row(list_widget_get(0));
        e = &cheats_menu_rows[selected];
        if (e->enabled) {
            new_value = e->on ^ 1;
            e->on = new_value;
            cheat_option_values[cheats_menu_rows[selected].type] = new_value;
            if (cheats_menu_rows[selected].type == 10) {
                cheat_big_clank[0] = new_value;
            }
            if (cheats_menu_rows[selected].type == 11) {
                cutscene_joint_scale_enabled[0] = e->on;
            }
            level_sound_play(4, 0, 0);
            list_widget_set_row_state(list_widget_get(0), selected, e->on ? 3 : 0);
        }
    } else if (hero_pad->menu_pressed & 0x10) {
        gui_screen_set_next(pause_list_menu_get());
        gui_screen_set_stopped(screen);
        level_sound_play(4, 0, 0);
    }
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00480800 */
