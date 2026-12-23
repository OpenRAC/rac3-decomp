#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mission_screen_set_mode.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* localdecomp:start func_L01_0048D588 */
__asm__(".extern D_L01_001D8BE0, 4");
extern void func_L01_0047EC88(void);
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern s32 collection_screen_cursor;
extern s32 level_sound_play(s32, s32, s32);
extern void *pause_menu_exit_screen(void);
extern void *pause_menu_main_screen(void);
extern void *pause_menu_quick_select_screen(void);
extern void *pause_options_menu_get(void *);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped(void *);
extern s32 gui_element_set_colour(s32, s32);
extern u32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
extern void items_screen_show_selected(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern u8 D_L01_001D672C_0048D588[] __attribute__((section(".sdata")));

/* Update callback of a screen with a cursor over two rows of five entries (`collection_screen_cursor`, 0-9).
   The d-pad moves the cursor with wrapping inside its column or row; Start, Triangle, L2 and R2
   leave for other screens. */
void collection_screen_update(void *screen) {
    s32 previous_selection;
    u32 buttons;
    u32 colour;

    func_L01_0047EC88();
    buttons = *(u32 *)(hero_pad[0] + 0x1C4);
    previous_selection = collection_screen_cursor;
    if (buttons & 0x800) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    } else if (buttons & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(screen);
    } else if (buttons & 0x1000) {
        level_sound_play(3, 0, 0);
        collection_screen_cursor -= 5;
        if (collection_screen_cursor < 0) {
            collection_screen_cursor += 10;
        }
    } else if (buttons & 0x4000) {
        level_sound_play(3, 0, 0);
        collection_screen_cursor += 5;
        if (collection_screen_cursor >= 10) {
            collection_screen_cursor -= 10;
        }
    } else if (buttons & 0x8000) {
        level_sound_play(3, 0, 0);
        collection_screen_cursor--;
        if (collection_screen_cursor < 0) {
            collection_screen_cursor = 4;
        } else if (collection_screen_cursor == 4) {
            collection_screen_cursor = 9;
        }
    } else if (buttons & 0x2000) {
        level_sound_play(3, 0, 0);
        collection_screen_cursor++;
        if (collection_screen_cursor >= 10) {
            collection_screen_cursor = 5;
        } else if (collection_screen_cursor == 5) {
            collection_screen_cursor = 0;
        }
    } else if (buttons & 1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_quick_select_screen());
        gui_screen_set_stopped(screen);
    } else if (buttons & 2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(0));
        gui_screen_set_stopped(screen);
    }
    if (collection_screen_cursor != previous_selection) {
        gui_element_set_colour(previous_selection + 0x25, 0x332299DE);
        color_pulse_blend(0x332299DE, 0x8066CCFF, 40, 0, 1, 1);
    }
    colour = color_pulse_blend(0x332299DE, 0x8066CCFF, 40, 0, 0, 1);
    gui_element_set_colour(collection_screen_cursor + 0x25, colour);
    items_screen_show_selected();
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C_0048D588[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_0048D588 */

/* localdecomp:start func_L01_0048D820 */

extern s32 collection_screen_image_buffer;
extern void buffer_pool_release(s32);
extern O_00489FA8 *image_loader_get(s32);
extern void disc_read_update(s32);
extern void gui_slot_release(s32);

/* Stop callback of the two-row cursor screen: returns its buffer to the pool, shuts down image
   loader 0 and releases GUI slots 15 to 20. */
void collection_screen_stop(void) {
    O_00489FA8 *loader;
    buffer_pool_release(collection_screen_image_buffer);
    loader = image_loader_get(0);
    loader->vt->f12(loader);
    disc_read_update(1);
    gui_slot_release(15);
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(18);
    gui_slot_release(19);
    gui_slot_release(20);
}
/* localdecomp:end func_L01_0048D820 */

/* localdecomp:start func_L01_0048D898 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the two-row cursor screen; only calls the shared pause-menu one, which is
   empty. */
void collection_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0048D898 */

/* localdecomp:start func_L01_0048D8B8 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the two-row cursor screen; only calls the shared pause-menu one. */
void collection_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0048D8B8 */

/* localdecomp:start func_L01_0048D8D8 */
extern s32 pause_menu_collection_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 collection_screen_record_ready;
extern s32 collection_screen_record[2];
extern void items_screen_start();
extern void collection_screen_stop();
extern void collection_screen_update();
extern void collection_screen_pre_draw_0048D8D8(void);
extern void collection_screen_post_draw_0048D8D8();
/* Returns the screen record of the two-row cursor screen, constructing it with its five
   callbacks on first use. */
s32 pause_menu_collection_screen(void) {
    if (collection_screen_record_ready == 0) {
        gui_screen_init(collection_screen_record, (s32)items_screen_start, (s32)collection_screen_stop, (s32)collection_screen_update, (s32)collection_screen_pre_draw_0048D8D8, (s32)collection_screen_post_draw_0048D8D8);
        collection_screen_record_ready = 1;
    }
    return (s32)collection_screen_record;
}
/* localdecomp:end func_L01_0048D8D8 */

/* localdecomp:start func_L01_0048D930 */
extern void mission_screen_set_mode(s32, s32);
extern s32 mission_screen_mode;
extern s32 mission_screen_level_filter;

/* Stores the mode and the level filter of the mission screen (probably a mission log). Mode 0 is
   the pause menu page; other modes leave the screen differently. A filter of -1 lists every
   level. */
void mission_screen_set_mode(s32 mode, s32 level_filter) { mission_screen_mode = mode; mission_screen_level_filter = level_filter; }
/* localdecomp:end func_L01_0048D930 */

/* localdecomp:start func_L01_0048D940 */
extern s32 mission_screen_rows;
extern s32 mission_list_count;
extern s32 mission_list_first_row;
extern void pause_menu_text_buffers_clear(void);
extern s32 save_screen_text_buffer(s32);

/* Prepares the mission list: clears the pause menu's buffers, points the list at save screen
   text buffer 0 (used here as scratch) and resets the entry count and first visible row. */
void mission_list_init(void) {
    pause_menu_text_buffers_clear();
    mission_screen_rows = save_screen_text_buffer(0);
    mission_list_count = 0;
    mission_list_first_row = 0;
}
/* localdecomp:end func_L01_0048D940 */

/* localdecomp:start func_L01_0048D970 */
extern s32 mission_list_count;
extern s32 mission_screen_level_filter;
extern s32 mission_screen_rows;
extern s32 save_screen_text_buffer(s32);
extern s32 mission_screen_list_build(s32, s32 *, s32, s32);

/* Gathers up to 409 mission entries that pass the level filter into the list buffer and stores
   their count, or 0 if none were found. */
void mission_screen_gather(void) {
    s32 list;
    mission_list_count = 0;
    list = save_screen_text_buffer(0);
    mission_screen_rows = list;
    if (mission_screen_list_build(list, &mission_list_count, 409, mission_screen_level_filter) == 0) {
        mission_list_count = 0;
    }
}
/* localdecomp:end func_L01_0048D970 */

/* localdecomp:start func_L01_0048D9B0 */
extern void mission_screen_gather(void);
extern s32 mission_list_count;
extern s32 mission_list_first_row;

/* Gathers the mission list again and keeps the first visible row below the entry count. */
void mission_list_refresh(void) {
    mission_screen_gather();
    if (mission_list_first_row >= mission_list_count) {
        mission_list_first_row = mission_list_count - 1;
    }
}
/* localdecomp:end func_L01_0048D9B0 */

/* localdecomp:start func_L01_0048D9E8 */
typedef struct {
    s32 w0;
    u8 b4;
    u8 b5;
    u8 pad6[2];
    s32 w8;
    s32 wC;
    u8 b10;
    u8 pad11[3];
} MissionListEntry;
typedef struct { s32 w0; s32 w4; } LevelNameTextIds;

extern void mission_list_refresh(void);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_colour(s32, s32);
extern s32 level_picture_id(s32);
__asm__(".extern D_L01_001D8C30, 4");
__asm__(".extern D_L01_001D8C78, 4");
__asm__(".extern D_L01_001D8C7C, 4");
__asm__(".extern D_L01_001D8C80, 4");
__asm__(".extern D_L01_001D8C84_0048D9E8, 4");
__asm__(".extern D_001D545C_0048D9E8, 4");
__asm__(".extern D_L01_001E0954_0048D9E8, 4");
extern s32 mission_screen_cursor;
extern s32 level_current;
extern MissionListEntry *mission_screen_rows_0048D9E8;
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E0954, 16");
extern s32 mission_picture_delay;
extern s32 mission_picture_delay_0048D9E8;
__asm__(".extern D_L01_001D8C38, 4");
extern char mission_level_name_text[] __attribute__((section(".sdata")));
extern char D_L01_001D8CD0[];
extern char D_L01_001D8CD8[];
extern LevelNameTextIds level_name_text_table[];

static __inline__ s32 name_b_0048D9E8(s32 n) {
    return n > 0 ? level_name_text_table[n % 60].w4 : level_name_text_table[1].w4;
}

static __inline__ s32 name_a_0048D9E8(s32 n) {
    return n > 0 ? level_name_text_table[n % 60].w0 : level_name_text_table[1].w0;
}

/* Refreshes the mission screen's four visible rows: name, color by state (completed, flag b5,
   other) and visibility of the separators. For the highlighted row it also fills the detail
   pane: title, description, planet image and names, and after a short delay the picture. */
void mission_screen_refresh_rows(void) {
    s32 row = 0;
    s32 rows_left;
    s32 entry_index;
    s32 show_separator;
    s32 second_name_id;
    s32 first_name_id;
    s32 n;

    mission_list_refresh();
    rows_left = 4;
    entry_index = mission_list_first_row;
    /* In scroll states 1 and 3 (moving down the list) the four rows start one entry earlier. */
    if (mission_screen_scroll_state[0] == 1 || mission_screen_scroll_state[0] == 3) {
        entry_index--;
    }
    gui_element_set_visible(0x160003, 0);
    gui_element_set_visible(0x160006, 0);
    gui_element_set_visible(0x160007, 0);
    if (mission_screen_scroll_state[0] == 0) {
        gui_element_set_text(0x160007, D_L01_001D8CD0);
    }
    switch (mission_screen_mode) {
    case 0:
    case 1:
        if (level_current == 0) {
            show_separator = 1;
        } else {
            n = 1;
        }
        gui_element_set_visible(0x160007, 0);
        break;
    }
    for (; rows_left > 0; rows_left--, row++, entry_index++) {
        if (entry_index >= 0 && entry_index < mission_list_count) {
            gui_element_set_flags(row + 0x160011, 1, 1);
            n = mission_list_count;
            show_separator = 0;
            if (n == 0 || n == 1) {
            } else if (n == 2) {
                if (row == 0) show_separator = 1;
            }
            if (n >= 3 && row < 2) show_separator = 1;
            gui_element_set_flags(row + 0x160016, 1, show_separator);
            gui_element_set_text(row + 0x160011, text_get(mission_screen_rows_0048D9E8[entry_index].w0));
            if (mission_screen_rows_0048D9E8[entry_index].w8 == 0x8D4) {
                gui_element_set_colour(row + 0x160011, 0x80808080);
            } else if (mission_screen_rows_0048D9E8[entry_index].b5 == 1) {
                gui_element_set_colour(row + 0x160011, 0x8066CCFF);
            } else {
                gui_element_set_colour(row + 0x160011, 0x666690CC);
            }
            if (row == mission_screen_cursor && mission_screen_scroll_state[0] == 0) {
                gui_element_set_text(0x160006, text_get(mission_screen_rows_0048D9E8[entry_index].w0));
                gui_element_set_flags(0x160006, 1, 1);
                gui_element_set_text(0x160003, text_get(mission_screen_rows_0048D9E8[entry_index].w8));
                gui_element_set_flags(0x160003, 1, 1);
                gui_element_set_sprite(0x160010, level_picture_id(mission_screen_rows_0048D9E8[entry_index].b10));
                gui_element_set_visible(0x160010, 1);
                switch (mission_screen_mode) {
                case 0:
                case 1:
                case 2:
                    second_name_id = name_b_0048D9E8(mission_screen_rows_0048D9E8[entry_index].b10);
                    first_name_id = name_a_0048D9E8(mission_screen_rows_0048D9E8[entry_index].b10);
                    if (second_name_id >= 0 && first_name_id >= 0) {
                        char *first_name = text_get(first_name_id);
                        libc_sprintf(mission_level_name_text, D_L01_001D8CD8, first_name, text_get(second_name_id));
                    } else {
                        libc_sprintf(mission_level_name_text, D_L01_001D8CD0);
                    }
                    break;
                default:
                    libc_sprintf(mission_level_name_text, D_L01_001D8CD0);
                    break;
                }
                gui_element_set_visible(0x160007, 1);
                gui_element_set_text(0x160007, mission_level_name_text);
                if ((mission_picture_delay_0048D9E8 = mission_picture_delay - 1) <= 0) {
                    mission_picture_delay = 0;
                    gui_element_set_sprite(0x160004, mission_screen_rows_0048D9E8[entry_index].wC);
                    gui_element_set_flags(0x160004, 1, 1);
                }
            }
        } else {
            gui_element_set_flags(row + 0x160011, 1, 0);
            gui_element_set_flags(row + 0x160016, 1, 0);
        }
        if (mission_list_count == 0 && row == 1) {
            gui_element_set_text(0x160012, text_get(0x15C7));
            gui_element_set_flags(0x160012, 1, 1);
            gui_element_set_flags(0x160017, 1, 1);
        }
    }
}
/* localdecomp:end func_L01_0048D9E8 */

/* localdecomp:start func_L01_0048DE98 */
__asm__(".extern D_L01_001D8C98, 4");
__asm__(".extern D_L01_001D8C9C, 4");
__asm__(".extern D_L01_001D8CA0, 4");
__asm__(".extern D_L01_001D8CA4, 4");
__asm__(".extern D_L01_001D8CA8, 4");
__asm__(".extern D_L01_001D8CCC, 4");
__asm__(".extern D_L01_001D8CE0, 4");
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 D_L01_001D8C98;
extern f32 D_L01_001D8C9C;
extern f32 mission_list_row_height;
extern f32 mission_screen_rows_y;
extern f32 mission_list_row_x;
extern f32 mission_list_scroll_offset;
extern f32 mission_list_separator_offset;
extern s32 gui_element_set_position(s32, f32, f32);

/* Positions the four mission rows and their separators, shifted by the current scroll offset
   (and by one row height while scrolling down). */
void mission_screen_place_rows(void) {
    f32 y;
    s32 i;

    y = mission_screen_rows_y + D_L01_001D8C98 + mission_list_scroll_offset;
    if (mission_screen_scroll_state[0] == 1 || mission_screen_scroll_state[0] == 3) {
        y -= mission_list_row_height;
    }
    for (i = 0; i < 4; i++) {
        gui_element_set_position(i + 0x160011, mission_list_row_x, y);
        gui_element_set_position(i + 0x160016, mission_list_row_x, y + mission_list_separator_offset);
        y += D_L01_001D8C9C;
        y += D_L01_001D8C98;
    }
}
/* localdecomp:end func_L01_0048DE98 */
