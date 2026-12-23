#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/replay_entry_available.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} OptionsRowValue;

/* localdecomp:start func_L01_0049E9F0 */
extern s32 challenge_mode_active(void);

/* Returns 1 if challenge mode is not active or unlocked is nonzero, else 0. */
s32 replay_entry_available(s32 unlocked) {
    s32 available = 0;
    if (challenge_mode_active() == 0 || unlocked != 0) {
        available = 1;
    }
    return available;
}
/* localdecomp:end func_L01_0049E9F0 */

/* localdecomp:start func_L01_0049EA38 */
extern UnlockMenuRow replay_menu_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern u8 story_flags[];
extern u32 D_00142C0C[];
extern u32 D_00142C4C[];
extern u32 D_00142C5C[];
extern u8 level_visited[8];
/* Recomputes which rows of the `replay_menu_rows` menu are unlocked. Rows of types 0 to 3 test
   stored flags; type 4 rows test a progress flag chosen by their label id, which only matters in
   challenge mode. */
void replay_menu_refresh_unlocks(void) {
    s32 i;
    s32 j;
    UnlockMenuRow *row;
    s32 progress_flag;

    for (i = 0; replay_menu_rows[i].x0 != 0; i++) {
        switch (replay_menu_rows[i].x10) {
        case 0:
            replay_menu_rows[i].x14 = (popup_seen_bits[(u32)replay_menu_rows[i].xC >> 2] & (1 << (replay_menu_rows[i].xC & 0x1F))) != 0;
            break;
        case 1:
            replay_menu_rows[i].x14 = 1;
            for (j = 0; ((s32 *)replay_menu_rows[i].xC)[j] != 0; j++) {
                replay_menu_rows[i].x14 = replay_menu_rows[i].x14 && (popup_seen_bits[((u32 *)replay_menu_rows[i].xC)[j] >> 2] & (1 << (((u32 *)replay_menu_rows[i].xC)[j] & 0x1F)));
            }
            break;
        case 2:
            replay_menu_rows[i].x14 = (popup_seen_bits[(u32)replay_menu_rows[i].xC >> 2] & (1 << (replay_menu_rows[i].xC & 0x1F))) != 0;
            break;
        case 3:
            replay_menu_rows[i].x14 = D_00142693[0] != 0;
            break;
        case 4:
        default:
            row = &replay_menu_rows[i];
            switch (row->x0) {
            case 0xE46: progress_flag = story_flags[0xCD]; break;
            case 0xE47: row->x14 = replay_entry_available(level_visited[7] != 0); continue;
            case 0xE49: progress_flag = story_flags[0xCE]; break;
            case 0xE4B: progress_flag = story_flags[0xCF]; break;
            case 0xBC5: progress_flag = story_flags[0xD1]; break;
            case 0xD3D: progress_flag = story_flags[0xD0]; break;
            case 0xE48: row->x14 = replay_entry_available(level_visited[0x1C] != 0); continue;
            case 0x52F: row->x14 = replay_entry_available(level_visited[0x18] != 0); continue;
            case 0x13A3: progress_flag = story_flags[0xC2]; break;
            case 0x15E9: row->x14 = replay_entry_available(level_visited[0x17] != 0); continue;
            case 0x15EA: row->x14 = replay_entry_available(level_visited[10] != 0); continue;
            case 0x15EB: row->x14 = replay_entry_available(level_visited[0x1B] != 0); continue;
            case 0x15EC: row->x14 = replay_entry_available(1); continue;
            case 0x15ED: progress_flag = story_flags[0xCC]; break;
            case 0x15EE: progress_flag = D_00142C0C[0]; progress_flag &= 0x1000; break;
            case 0x15EF: row->x14 = replay_entry_available(level_visited[6] != 0); continue;
            case 0x15F0: progress_flag = story_flags[0x3C]; break;
            case 0x15F1: progress_flag = D_00142C4C[0]; progress_flag &= 0x8000; break;
            case 0x15F2: progress_flag = D_00142C5C[0]; progress_flag &= 0x10000000; break;
            default: continue;
            }
            row->x14 = replay_entry_available(progress_flag != 0);
            break;
        }
    }
}
/* localdecomp:end func_L01_0049EA38 */

/* localdecomp:start func_L01_0049EE28 */
__asm__(".extern D_L01_001D954C, 4");
extern s32 replay_menu_selected_row;
extern UnlockMenuRow replay_menu_rows[];
extern u8 popup_queue[];
extern u8 D_L01_001426E0[];
extern s32 popup_queue_push(void *, s32);
extern void popup_queue_show_next(void *);
extern void request_level_change(s32, s32);

/* Activates the selected row of the `replay_menu_rows` menu, if it is unlocked: types 0 and 1 queue
   and start one entry or a list of entries; other rows request a change to the level that goes
   with their label id. */
void replay_menu_activate_row(void) {
    s32 i;
    u32 t;

    if (!replay_menu_rows[replay_menu_selected_row].x14) {
        return;
    }
    switch (replay_menu_rows[replay_menu_selected_row].x10) {
    case 0:
        popup_queue_push(popup_queue, replay_menu_rows[replay_menu_selected_row].xC);
        popup_queue_show_next(popup_queue);
        return;
    case 1:
        for (i = 0; ((s32 *)replay_menu_rows[replay_menu_selected_row].xC)[i] != 0; i++) {
            popup_queue_push(popup_queue, ((s32 *)replay_menu_rows[replay_menu_selected_row].xC)[i]);
        }
        popup_queue_show_next(popup_queue);
        return;
    case 2:
    case 3:
        return;
    case 4:
    default:
        if (!replay_menu_rows[replay_menu_selected_row].x14) {
            return;
        }
        switch (replay_menu_rows[replay_menu_selected_row].x0) {
        case 0xE46:
            D_L01_001426E0[0x71] = 0x27;
            t = 0xFFFFFFFF;
            D_L01_001426E0[0x72] = t;
            request_level_change(4, 1);
            break;
        case 0xE47: request_level_change(7, 1); break;
        case 0xE48: request_level_change(0x1C, 1); break;
        case 0xE49: request_level_change(0x1D, 1); break;
        case 0xE4B: request_level_change(0xC, 1); break;
        case 0xBC5: request_level_change(0x12, 1); break;
        case 0xD3D: request_level_change(0x1A, 1); break;
        case 0x15E9: request_level_change(0x17, 1); break;
        case 0x15EA: request_level_change(0xA, 1); break;
        case 0x15EB: request_level_change(0x1B, 1); break;
        case 0x15EC: request_level_change(1, 1); break;
        case 0x15ED:
            D_L01_001426E0[0x71] = 8;
            D_L01_001426E0[0x72] = 1;
            request_level_change(1, 1);
            break;
        case 0x15EE: request_level_change(2, 1); break;
        case 0x15EF: request_level_change(6, 1); break;
        case 0x15F0: request_level_change(9, 1); break;
        case 0x15F1: request_level_change(0x10, 1); break;
        case 0x15F2: request_level_change(0x15, 1); break;
        case 0x52F: request_level_change(0x18, 1); break;
        case 0x13A3: request_level_change(0x17, 1); break;
        }
        return;
    }
}
/* localdecomp:end func_L01_0049EE28 */

LINKER_REMNANT("asm/levels", func_L01_0049F150);

/* localdecomp:start func_L01_0049F168 */
extern void options_menu_enter(void);
extern void options_menu_exit_0049F168(void);
extern void options_menu_update_0049F168(void);
extern void options_menu_pre_draw_0049F168(void);
extern void options_menu_post_draw_0049F168(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
__asm__(".extern D_L01_001E0C58, 4");
extern s32 options_menu_screen_record_0_ready;
__asm__(".extern D_L01_001E0C78, 4");
extern s32 options_menu_screen_record_1_ready;
__asm__(".extern D_L01_001E0C98, 4");
extern s32 options_menu_screen_record_2_ready;
__asm__(".extern D_L01_001E0CB8, 4");
extern s32 options_menu_screen_record_3_ready;
__asm__(".extern D_L01_001E0C40, 8");
extern s32 options_menu_screen_record_0[2];
__asm__(".extern D_L01_001E0C60, 8");
extern s32 options_menu_screen_record_1[2];
__asm__(".extern D_L01_001E0C80, 8");
extern s32 options_menu_screen_record_2[2];
__asm__(".extern D_L01_001E0CA0, 8");
extern s32 options_menu_screen_record_3[2];
extern PauseOptionsScreenTable options_menu_screen_table[];
/* Returns options menu screen record number idx. All four records share the same callbacks and
   are constructed on first use. */
s32 options_menu_get_screen(s32 idx) {
    PauseOptionsScreenTable screens;
    if (options_menu_screen_record_0_ready == 0) {
        gui_screen_init(options_menu_screen_record_0, (s32)options_menu_enter, (s32)options_menu_exit_0049F168, (s32)options_menu_update_0049F168, (s32)options_menu_pre_draw_0049F168, (s32)options_menu_post_draw_0049F168);
        options_menu_screen_record_0_ready = 1;
    }
    if (options_menu_screen_record_1_ready == 0) {
        gui_screen_init(options_menu_screen_record_1, (s32)options_menu_enter, (s32)options_menu_exit_0049F168, (s32)options_menu_update_0049F168, (s32)options_menu_pre_draw_0049F168, (s32)options_menu_post_draw_0049F168);
        options_menu_screen_record_1_ready = 1;
    }
    if (options_menu_screen_record_2_ready == 0) {
        gui_screen_init(options_menu_screen_record_2, (s32)options_menu_enter, (s32)options_menu_exit_0049F168, (s32)options_menu_update_0049F168, (s32)options_menu_pre_draw_0049F168, (s32)options_menu_post_draw_0049F168);
        options_menu_screen_record_2_ready = 1;
    }
    if (options_menu_screen_record_3_ready == 0) {
        gui_screen_init(options_menu_screen_record_3, (s32)options_menu_enter, (s32)options_menu_exit_0049F168, (s32)options_menu_update_0049F168, (s32)options_menu_pre_draw_0049F168, (s32)options_menu_post_draw_0049F168);
        options_menu_screen_record_3_ready = 1;
    }
    screens = options_menu_screen_table[0];
    return *(s32 *)(screens.b + (idx << 2));
}
/* localdecomp:end func_L01_0049F168 */

/* localdecomp:start func_L01_0049F2C8 */
extern u8 display_is_50hz[];
extern s32 D_L01_001E0CD0[2];
__asm__(".extern D_L01_001E0CD0_0049F2C8, 4");
extern s32 D_L01_001E0CD0_0049F2C8;
extern s32 D_L01_001E0CC0[2];
extern OptionsRowValue options_rows[];
extern u8 options_menu_layout[];
extern void options_menu_build_label_tables(void);
extern void options_menu_load(void);
extern void options_menu_image_load(void);
extern void options_menu_list_create(void);
extern void options_menu_refresh_values(void);
extern void options_menu_layout_button_labels(void);
extern s32 text_get(s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void options_menu_layout_build(void *);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 image_loader_get(s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void gui_l01_container_create(s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
__asm__(".extern D_L01_001D9578_0049F2C8, 4");
extern f32 options_list_top_y;
__asm__(".extern D_L01_001D957C_0049F2C8, 4");
extern f32 options_list_row_spacing;
__asm__(".extern D_L01_001D9580_0049F2C8, 4");
extern f32 options_list_name_x;
__asm__(".extern D_L01_001D9584_0049F2C8, 4");
extern f32 options_list_value_x;
__asm__(".extern D_L01_001D9588_0049F2C8, 4");
extern f32 options_list_name_width;
__asm__(".extern D_L01_001D958C, 4");
extern f32 options_slider_height;

/* Enter callback of the options menu: reads the camera setting, builds the value and button
   label tables, loads the current values, creates the frame, layout, list and camera speed
   slider, and selects the control scheme value matching the camera setting. */
void options_menu_enter(void) {
    s32 i = 0;
    f32 inset_x = 0.0035000001f;
    f32 inset_y = 0.006f;
    s32 speed_row = 3;
    u8 view_setting = display_is_50hz[0xA4];
    if (view_setting == 2) {
        D_L01_001E0CD0[0] = view_setting;
    } else if (view_setting == 1) {
        D_L01_001E0CD0[0] = view_setting;
    } else {
        D_L01_001E0CD0_0049F2C8 = 0;
    }
    D_L01_001E0CC0[i] = D_L01_001E0CD0[i];
    options_menu_build_label_tables();
    options_menu_load();
    options_menu_image_load();
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5, 0.0f);
    options_menu_layout_build(options_menu_layout);
    gui_slot_assign(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035000001f, 0.006f);
    gui_element_set_font(0x54000A, 1);
    gui_element_set_font(0x54000E, 1);
    gui_element_set_font(0x540012, 1);
    gui_element_set_font(0x540016, 1);
    gui_element_set_font(0x54001A, 1);
    gui_element_set_font(0x54001E, 1);
    gui_element_set_font(0x540022, 1);
    gui_element_set_font(0x540026, 1);
    gui_element_set_font(0x54002A, 1);
    gui_element_set_font(0x54002E, 1);
    gui_element_set_font(0x540032, 1);
    gui_element_set_font(0x540036, 1);
    gui_sprite_set_image_loader_by_id(0x540003, image_loader_get(0));
    gui_element_set_visible(0x540003, 0);
    gui_element_set_sprite(0x540003, 0);
    gui_sprite_set_fade_frames_by_id(0x540003, 1, 8);
    options_menu_list_create();
    gui_l01_container_create(0x54003A);
    gui_outline_create(0x54003D, 0x706EC8FF, options_list_name_x + options_list_name_width, options_list_top_y + options_list_row_spacing * speed_row, 0.01953f, 0.040868f, 0.0035000001f, 0.006f);
    gui_outline_create(0x54003C, 0x332299DE, ((options_list_name_x + options_list_name_width) + options_list_value_x) * 0.5f, options_list_top_y + options_list_row_spacing * speed_row, options_list_value_x - (options_list_name_x + options_list_name_width), options_slider_height, 0.0035000001f, 0.006f);
    gui_sprite_create(0x54003B, 0x332299DE, (options_list_name_x + options_list_name_width) + inset_x, options_list_top_y + options_list_row_spacing * speed_row, (options_list_value_x - (options_list_name_x + options_list_name_width)) - (inset_x + inset_x), options_slider_height - (inset_y + inset_y), 0);
    func_L01_00516B90(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    gui_container_add(0x540000, 0x54003A);
    gui_element_set_colour(0x54003C, 0x331465B7);
    gui_element_set_colour(0x54003B, 0x60000000);
    view_setting = display_is_50hz[0xA4];
    switch (view_setting) {
    case 0:
        D_L01_001E0CD0[i] = 0;
        options_rows[i].a = 0;
        break;
    case 1:
        D_L01_001E0CD0[i] = 1;
        options_rows[i].a = 2;
        break;
    case 2:
        D_L01_001E0CD0[i] = 2;
        options_rows[i].a = 1;
        break;
    }
    options_menu_refresh_values();
    options_menu_layout_button_labels();
}
/* localdecomp:end func_L01_0049F2C8 */

/* localdecomp:start func_L01_0049F798 */
extern u8 *hero_pad;
__asm__(".extern D_001D52FC_0049F798, 16");
extern u8 D_L01_001D672C_0049F798;
__asm__(".extern D_L01_001D672C_0049F798, 16");
extern void gui_element_set_visible_0049F798(s32, s32);
extern void gui_element_set_sprite_0049F798(s32, s32);
extern s32 list_widget_get(s32);
extern void list_widget_update(s32, s32);
extern void options_menu_input(s32);
extern void options_menu_refresh_values_0049F798(void);
extern void options_menu_refresh_button_labels(void);
extern void options_menu_layout_button_labels_0049F798(void);
extern void options_menu_place_speed_slider(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern void gui_screen_set_stopped(s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);

/* Update callback of the options menu: moves the list, handles input, refreshes value labels,
   button labels, label frames and the speed slider, and closes the screen when a close has been
   requested. */
void options_menu_update(s32 screen)
{
    s32 pressed = *(s32 *)(hero_pad + 0x1C4);

    gui_element_set_visible_0049F798(0x540003, 1);
    gui_element_set_sprite_0049F798(0x540003, 1);
    list_widget_update(list_widget_get(0), pressed);
    options_menu_input(screen);
    options_menu_refresh_values_0049F798();
    options_menu_refresh_button_labels();
    options_menu_layout_button_labels_0049F798();
    options_menu_place_speed_slider();
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C_0049F798 == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_0049F798 */

/* localdecomp:start func_L01_0049F868 */
extern void gui_slot_release(s32);
extern void options_camera_set(void);
extern void disc_read_update(s32);

/* Exit callback of the options menu: frees its GUI slots, applies the camera setting and
   releases the image loader, then waits for any pending disc read. */
void options_menu_exit(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    options_camera_set();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049F868 */

/* localdecomp:start func_L01_0049F8A8 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_draw_empty`,
   which is empty. */
void options_menu_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049F8A8 */

/* localdecomp:start func_L01_0049F8C8 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_post_draw`. */
void options_menu_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0049F8C8 */
