#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_assign.h"

typedef struct {
    int f0;
    char pad[64];
} WeaponMenuCell;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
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
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} WeaponIconRow;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } QuickSelectIconRow;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u8 item_weapon_rows[];
extern WeaponIconRow weapon_table_l01[];
extern s32 gui_element_set_sprite(s32, s32);
extern u8 item_owned[];
extern void gui_element_set_flags(s32, s32, s32);
extern Obj *image_loader_get(s32);
extern void buffer_pool_release(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32 a0);
extern void disc_read_update(s32 a0);
extern s32 quick_select_edit_ring;
extern s32 quick_select_edit_cursor;
extern s32 quick_select_edit_ring0_items[2];
extern s32 quick_select_edit_ring1_items[2];
extern s32 quick_select_item_at(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;

/* localdecomp:start func_L01_00489410 */
extern u8 *grid_5x4_id_00489410(u8 *a0, s32 a1, s32 a2);
extern u8 item_owned[];
extern f32 quick_select_xp_bar_width;
extern f32 quick_select_xp_bar_height;
extern int quick_select_item_at_00489410(int, int, int);
extern void gui_element_set_flags_00489410(int, int, int);
extern void hud_weapon_xp_bar_set(s32, s32, f32, f32);

/* Updates the progress bar under every cell of the quick select weapon grid, hiding it for
   weapons not owned. */
void quick_select_xp_bars_update(void) {
    int row;
    int column;
    int item;
    int bar_id;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 5; column++) {
            bar_id = ((int (*)(int, int, int))grid_5x4_id_00489410)(0x19004D, column, row);
            item = quick_select_item_at_00489410(0, column, row);
            if (item_owned[item] != 0) {
                gui_element_set_flags_00489410(bar_id, 1, 1);
                hud_weapon_xp_bar_set(item, bar_id, quick_select_xp_bar_width, quick_select_xp_bar_height);
            } else {
                gui_element_set_flags_00489410(bar_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489410 */

/* localdecomp:start func_L01_004894F8 */
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_row;
extern s32 quick_select_edit_ring;
extern s32 quick_select_edit_ring0_items[2];
extern s32 quick_select_edit_ring1_items[2];
extern s32 quick_select_edit_cursor;
extern u8 item_owned[];
extern s32 quick_select_item_at(s32, s32, s32);
/* Puts the item under the grid cursor into the current slot of the ring being edited, removing
   any other copy of it from that ring, and advances the ring cursor. Does nothing for an empty
   or unowned cell. */
void quick_select_assign(void) {
    s32 item;
    s32 slot;
    item = quick_select_item_at(quick_select_cursor_grid, quick_select_cursor_column, quick_select_cursor_row);
    switch (quick_select_edit_ring) {
    case 0:
        if (item == 0 || item_owned[item] == 0) {
            break;
        }
        for (slot = 0; slot < 8; slot++) {
            if (quick_select_edit_ring0_items[slot] == item) {
                quick_select_edit_ring0_items[slot] = 0;
            }
        }
        quick_select_edit_ring0_items[quick_select_edit_cursor] = item;
        quick_select_edit_cursor++;
        break;
    case 1:
        if (item == 0 || item_owned[item] == 0) {
            break;
        }
        for (slot = 0; slot < 8; slot++) {
            if (quick_select_edit_ring1_items[slot] == item) {
                quick_select_edit_ring1_items[slot] = 0;
            }
        }
        quick_select_edit_ring1_items[quick_select_edit_cursor] = item;
        quick_select_edit_cursor++;
        break;
    }
}
/* localdecomp:end func_L01_004894F8 */

/* localdecomp:start func_L01_004895E8 */
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 quick_select_edit_cursor_004895E8;
__asm__(".extern D_L01_001D8844_004895E8, 4");
extern s32 quick_select_edit_ring_004895E8;
__asm__(".extern D_L01_001D8790_004895E8, 4");
extern s32 level_sound_play(s32, s32, s32);
extern void quick_select_assign_004895E8(void);
extern s32 pause_menu_gadget_screen(void);
extern s32 pause_menu_collection_screen(void);
extern s32 pause_menu_quick_select_screen_004895E8(void);
extern void gui_screen_set_next_004895E8(s32);
extern void gui_screen_set_stopped_004895E8(void *);
extern s32 gui_model_set_frame(s32, f32);

/* Handles the quick select page's ring buttons: L1 and R1 move the ring cursor, cross assigns,
   square switches ring and L2 or R2 change page. Then wraps the cursor to 0..7 and turns the
   ring pointer to it. */
void quick_select_input_update(void) {
    s32 slot;
    s32 pressed;
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 4) {
        level_sound_play(3, 0, 0);
        quick_select_edit_cursor_004895E8 = quick_select_edit_cursor_004895E8 - 1;
    } else if (pressed & 8) {
        level_sound_play(3, 0, 0);
        quick_select_edit_cursor_004895E8 = quick_select_edit_cursor_004895E8 + 1;
    } else if (pressed & 0x40) {
        level_sound_play(4, 0, 0);
        quick_select_assign_004895E8();
    } else if (pressed & 0x80) {
        level_sound_play(4, 0, 0);
        if (quick_select_edit_ring_004895E8 == 0) {
            quick_select_edit_ring_004895E8 = 1;
        } else {
            quick_select_edit_ring_004895E8 = 0;
        }
    } else if (pressed & 1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next_004895E8(pause_menu_gadget_screen());
        gui_screen_set_stopped_004895E8((void *)pause_menu_quick_select_screen_004895E8());
    } else if (pressed & 2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next_004895E8(pause_menu_collection_screen());
        gui_screen_set_stopped_004895E8((void *)pause_menu_quick_select_screen_004895E8());
    }
    slot = quick_select_edit_cursor_004895E8;
    if (slot > -1) { } else { slot = 7; }
    slot = (slot > 7) ? 0 : slot;
    quick_select_edit_cursor_004895E8 = slot;
    gui_model_set_frame(0x190001, (f32)slot);
}
/* localdecomp:end func_L01_004895E8 */

/* localdecomp:start func_L01_00489758 */
extern s32 gui_element_set_sprite(s32, s32);
extern u8 *grid_5x4_id(u8 *a0, s32 a1, s32 a2);
extern WeaponIconRow weapon_table_l01[];

extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern int quick_select_item_at(int, int, int);
extern void gui_element_set_flags(int, int, int);

/* Sets the sprite of each weapon cell on the quick select page and shows it only if the weapon
   is owned. */
void quick_select_weapon_icons_update(void)
{
    int row;
    int column;
    int item;
    int icon_id;
    VendorPricedRow *entry;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 5; column++) {
            item = quick_select_item_at(0, column, row);
            icon_id = ((int (*)(int, int, int))grid_5x4_id)(0x190039, column, row);
            if (item != 0) {
                gui_element_set_flags(icon_id, 1, item_owned[item]);
                entry = &((VendorPricedRow *)&weapon_table_l01)[item_weapon_rows[item]];
                ((void (*)(int, int))gui_element_set_sprite)(icon_id, entry->unk38);
            } else {
                gui_element_set_flags(icon_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489758 */

/* localdecomp:start func_L01_00489870 */
extern s32 gui_element_set_sprite(s32, s32);
extern u8 *grid_4x2_id(u8 *a0, s32 a1, s32 a2);
extern WeaponIconRow weapon_table_l01[];

extern u8 item_weapon_rows[];
extern u8 item_owned[];
extern s32 quick_select_item_at(s32, s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);

/* Sets the sprite of each gadget cell on the quick select page and shows it only if the item is
   owned; item 20 uses a fixed sprite. */
void quick_select_gadget_icons_update(void) {
    s32 column;
    s32 row;
    s32 item;
    s32 icon_id;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 4; column++) {
            item = quick_select_item_at(1, column, row);
            icon_id = ((s32 (*)(s32, s32, s32))grid_4x2_id)(0x190069, column, row);
            if (item != 0) {
                if (item == 20) {
                    ((void (*)(s32, s32))gui_element_set_sprite)(icon_id, 0xEAC9);
                } else {
                    ((void (*)(s32, s32))gui_element_set_sprite)(icon_id, ((Entry_00485FF8 *)(item_weapon_rows[item] * 240 + (s32)((Entry_00485FF8 *)&weapon_table_l01)))->f56);
                }
                gui_element_set_visible(icon_id, item_owned[item] != 0);
            } else {
                gui_element_set_flags(icon_id, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00489870 */

/* localdecomp:start func_L01_004899B0 */
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;
extern s32 quick_select_cursor_grid;
extern s32 level_sound_play(s32, s32, s32);
extern s32 gui_element_set_colour(s32, u32);

/* Moves the cursor in the quick select weapon grid from the d-pad: up and down wrap, and going
   past the left or right edge in the lower two rows moves to the gadget grid. */
void quick_select_weapon_grid_move(void) {
    s32 pressed = *(s32 *)(hero_pad + 0x1C4);

    if (pressed & 0x1000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_row--;
        if (quick_select_cursor_row < 0) {
            quick_select_cursor_row = 3;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
        gui_element_set_colour(0x19000F, 0x402299DE);
    } else if (pressed & 0x4000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_row++;
        if (quick_select_cursor_row >= 4) {
            quick_select_cursor_row = 0;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
        gui_element_set_colour(0x19000F, 0x402299DE);
    } else if (pressed & 0x8000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_column--;
        if (quick_select_cursor_column < 0) {
            if (quick_select_cursor_row < 2) {
                quick_select_cursor_column = 4;
            } else {
                quick_select_cursor_row -= 2;
                quick_select_cursor_column = 3;
                quick_select_cursor_grid = 1;
            }
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
        gui_element_set_colour(0x19000F, 0x402299DE);
    } else if (pressed & 0x2000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_column++;
        if (quick_select_cursor_column >= 5) {
            quick_select_cursor_column = 0;
            if (quick_select_cursor_row >= 2) {
                quick_select_cursor_row -= 2;
                quick_select_cursor_grid = 1;
            }
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
        gui_element_set_colour(0x19000F, 0x402299DE);
    }
}
/* localdecomp:end func_L01_004899B0 */

/* localdecomp:start func_L01_00489B30 */
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;
extern s32 quick_select_cursor_grid;
extern s32 level_sound_play(s32, s32, s32);
extern s32 gui_element_set_colour(s32, u32);

/* Moves the cursor in the quick select gadget grid from the d-pad: up and down wrap, and going
   past the left or right edge returns to the weapon grid, two rows lower. */
void quick_select_gadget_grid_move(void) {
    s32 pressed = *(s32 *)(hero_pad + 0x1C4);

    if (pressed & 0x1000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_row--;
        if (quick_select_cursor_row < 0) {
            quick_select_cursor_row = 1;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
    } else if (pressed & 0x4000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_row++;
        if (quick_select_cursor_row > 1) {
            quick_select_cursor_row = 0;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
    } else if (pressed & 0x8000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_column--;
        if (quick_select_cursor_column < 0) {
            quick_select_cursor_column = 4;
            quick_select_cursor_grid = 0;
            quick_select_cursor_row += 2;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
    } else if (pressed & 0x2000) {
        level_sound_play(3, 0, 0);
        quick_select_cursor_column++;
        if (quick_select_cursor_column > 3) {
            quick_select_cursor_column = 0;
            quick_select_cursor_grid = 0;
            quick_select_cursor_row += 2;
        }
        gui_element_set_colour(0x19000E, 0x402299DE);
    }
}
/* localdecomp:end func_L01_00489B30 */

/* localdecomp:start func_L01_00489C68 */
extern s32 quick_select_cursor_grid;
extern void quick_select_weapon_grid_move(void);
extern void quick_select_gadget_grid_move(void);

/* Runs the cursor movement for whichever quick select grid is selected. */
void quick_select_cursor_move(void) {
    switch (quick_select_cursor_grid) {
    case 0:
        quick_select_weapon_grid_move();
        break;
    case 1:
        quick_select_gadget_grid_move();
        break;
    }
}
/* localdecomp:end func_L01_00489C68 */

/* localdecomp:start func_L01_00489CB0 */
extern void gui_element_set_colour_00489CB0(s32 a0, u32 a1);
extern u8 *grid_4x2_id(u8 *a0, s32 a1, s32 a2);
extern u8 *grid_5x4_id(u8 *a0, s32 a1, s32 a2);
/* Sets the color of one cell's icon on the quick select page. The column and row reach the id
   function in the argument registers they arrived in. */
void quick_select_cell_color_set(s32 grid, s32 column, s32 row, s32 color) {
    switch (grid) {
    case 0:
        ((void (*)(void *, s32))gui_element_set_colour_00489CB0)(((void * (*)(s32))grid_5x4_id)(0x190039), color);
        break;
    case 1:
        ((void (*)(void *, s32))gui_element_set_colour_00489CB0)(((void * (*)(s32))grid_4x2_id)(0x190069), color);
        break;
    }
}
/* localdecomp:end func_L01_00489CB0 */

/* localdecomp:start func_L01_00489D20 */
extern s32 gui_element_set_sprite_00489D20(s32, s32);
extern s32 gui_element_set_visible_00489D20(s32, s32);
extern void quick_select_cell_color_set_00489D20(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 quick_select_highlight_column;
extern s32 quick_select_highlight_row;
extern s32 quick_select_highlight_grid;
extern s32 quick_select_cursor_column_00489D20;
extern s32 quick_select_cursor_row_00489D20;
extern s32 quick_select_cursor_grid_00489D20;
extern u8 D_L01_001D672C_00489D20;
__asm__(".extern D_L01_001D672C_00489D20, 16");
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern void quick_select_weapon_icons_update_00489D20(void);
extern void quick_select_gadget_icons_update_00489D20(void);
extern void gui_highlight_step_pulse(void);
extern void gui_highlight_apply_pulse(s32);
extern void quick_select_item_text_update(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next_00489D20(s32);
extern void gui_screen_set_stopped_00489D20(s32);
extern s32 level_sound_play(s32, s32, s32);
extern s32 pause_menu_main_screen(void);
extern void quick_select_input_update_00489D20(void);
extern void quick_select_cursor_move_00489D20(void);
extern void quick_select_page_cursor_move(void);
extern void quick_select_stat_line_update(void);
extern void quick_select_xp_bars_update_00489D20(void);
extern void quick_l01_select_ring_draw(void);
extern void quick_select_cursor_icon_update(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);

/* Per-frame update of the quick select page: highlights the selected cell, redraws the grids,
   ring and description, and handles leaving the page. */
void quick_select_screen_update(s32 screen) {
    s32 pressed;

    gui_element_set_sprite_00489D20(0x190002, 1);
    gui_element_set_visible_00489D20(0x190002, 1);
    if (quick_select_highlight_column != quick_select_cursor_column_00489D20 || quick_select_highlight_row != quick_select_cursor_row_00489D20 || quick_select_highlight_grid != quick_select_cursor_grid_00489D20) {
        if (quick_select_highlight_column >= 0 && quick_select_highlight_row >= 0 && quick_select_highlight_grid >= 0) {
            quick_select_cell_color_set_00489D20(quick_select_highlight_grid, quick_select_highlight_column, quick_select_highlight_row, 0x706EC8FF);
        }
    }
    quick_select_cell_color_set_00489D20(quick_select_cursor_grid_00489D20, quick_select_cursor_column_00489D20, quick_select_cursor_row_00489D20, 0x80FFFFFF);
    quick_select_highlight_column = quick_select_cursor_column_00489D20;
    quick_select_highlight_row = quick_select_cursor_row_00489D20;
    quick_select_highlight_grid = quick_select_cursor_grid_00489D20;
    quick_select_weapon_icons_update_00489D20();
    quick_select_gadget_icons_update_00489D20();
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0x19000E);
    gui_highlight_apply_pulse(0x19000F);
    gui_highlight_apply_pulse(0x190001);
    quick_select_item_text_update();
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 0x900) {
        gui_screen_set_next_00489D20(pause_menu_exit_screen());
        gui_screen_set_stopped_00489D20(screen);
    } else if (pressed & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next_00489D20(pause_menu_main_screen());
        gui_screen_set_stopped_00489D20(screen);
    }
    quick_select_input_update_00489D20();
    quick_select_cursor_move_00489D20();
    quick_select_page_cursor_move();
    quick_select_stat_line_update();
    quick_select_xp_bars_update_00489D20();
    quick_l01_select_ring_draw();
    quick_select_cursor_icon_update();
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped_00489D20(screen);
        if (D_L01_001D672C_00489D20 == 0) {
            gui_screen_set_next_00489D20(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00489D20 */

/* localdecomp:start func_L01_00489F00 */
__asm__(".extern D_001D4C60, 32");
__asm__(".extern D_001D4C80, 32");
extern s32 quick_select_image_buffer;
extern s32 quick_select_image_work_buffer;
extern s32 quick_select_edit_ring0_items_00489F00[2];
extern s32 quick_select_edit_ring1_items_00489F00[2];
extern s32 quick_select_rings;
extern s32 front_quick_select_items_second;
extern Obj *image_loader_get(s32);
extern void buffer_pool_release(s32);
extern void gui_slot_release(s32);
extern void disc_read_update(s32);

/* Exit handler of the quick select page: frees its image buffers and GUI slots and writes the
   edited rings back to the player's quick select rings. */
void quick_select_screen_stop(void) {
    Obj *loader;
    buffer_pool_release(quick_select_image_buffer);
    buffer_pool_release(quick_select_image_work_buffer);
    loader = image_loader_get(0);
    loader->vt->fn(loader);
    disc_read_update(1);
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(19);
    func_L01_00487F50_00489F00(quick_select_edit_ring0_items_00489F00, &quick_select_rings);
    func_L01_00487F50_00489F00(quick_select_edit_ring1_items_00489F00, &front_quick_select_items_second);
}
/* localdecomp:end func_L01_00489F00 */

/* localdecomp:start func_L01_00489F90 */
extern void pause_menu_screen_draw_empty();

/* Quick select screen callback that forwards to the shared handler `pause_menu_screen_draw_empty`. */
void quick_select_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00489F90 */

/* localdecomp:start func_L01_00489FB0 */
extern void pause_menu_screen_post_draw();

/* Quick select screen callback that forwards to the shared handler `pause_menu_screen_post_draw`. */
void quick_select_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00489FB0 */

/* localdecomp:start func_L01_00489FD0 */
extern s32 pause_menu_quick_select_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 quick_select_screen_record_ready;
extern s32 quick_select_screen_record[2];
extern void quick_select_menu_build();
extern void quick_select_screen_stop();
extern void quick_select_screen_update();
extern void quick_select_screen_pre_draw_00489FD0(void);
extern void quick_select_screen_post_draw_00489FD0();
/* Returns the quick select page's screen record, registering its callbacks the first time. */
s32 pause_menu_quick_select_screen(void) {
    if (quick_select_screen_record_ready == 0) {
        gui_screen_init(quick_select_screen_record, (s32)quick_select_menu_build, (s32)quick_select_screen_stop, (s32)quick_select_screen_update, (s32)quick_select_screen_pre_draw_00489FD0, (s32)quick_select_screen_post_draw_00489FD0);
        quick_select_screen_record_ready = 1;
    }
    return (s32)quick_select_screen_record;
}
/* localdecomp:end func_L01_00489FD0 */

/* localdecomp:start func_L01_0048A028 */
extern s32 pause_menu_galaxy_map_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 galaxy_map_screen_record_ready;
extern s32 galaxy_map_screen_record[2];
extern void galaxy_map_menu_build();
extern void galaxy_map_screen_stop();
extern void galaxy_map_screen_update();
extern void galaxy_map_screen_pre_draw(void);
extern void galaxy_map_screen_post_draw();
/* Returns the planet map page's screen record, registering its callbacks the first time. */
s32 pause_menu_galaxy_map_screen(void) {
    if (galaxy_map_screen_record_ready == 0) {
        gui_screen_init(galaxy_map_screen_record, (s32)galaxy_map_menu_build, (s32)galaxy_map_screen_stop, (s32)galaxy_map_screen_update, (s32)galaxy_map_screen_pre_draw, (s32)galaxy_map_screen_post_draw);
        galaxy_map_screen_record_ready = 1;
    }
    return (s32)galaxy_map_screen_record;
}
/* localdecomp:end func_L01_0048A028 */

/* localdecomp:start func_L01_0048A080 */
extern s32 galaxy_map_opener_screen;

/* Stores the value in `galaxy_map_opener_screen` if that is still zero and returns 1, otherwise returns 0. */
s32 galaxy_map_opener_set_once(s32 value) {
    s32 stored = 0;
    if (galaxy_map_opener_screen == 0) {
        galaxy_map_opener_screen = value;
        stored = 1;
    }
    return stored;
}
/* localdecomp:end func_L01_0048A080 */
