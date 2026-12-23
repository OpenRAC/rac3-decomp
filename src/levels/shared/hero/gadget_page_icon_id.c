#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/gadget_page_icon_id.h"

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
} Entry_00483CD8;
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
extern void gui_screen_set_next(s32);
extern s32 pause_menu_exit_screen(void);
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u8 item_weapon_rows[];
extern Entry_00483CD8 weapon_table_l01[];
extern s32 gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern u8 item_owned[];
extern void gui_element_set_flags(s32, s32, s32);
extern Obj *image_loader_get(s32);
extern void buffer_pool_release(s32);
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern s32 weapon_menu_screen(void);
extern int pause_menu_selected_item(int);

/* localdecomp:start func_L01_004874F8 */
/* Returns the GUI element id of the icon in a gadget page slot (0xF001B onwards). */
s32 gadget_page_icon_id(s32 slot) {
    return slot + 0xF001B;
}
/* localdecomp:end func_L01_004874F8 */

/* localdecomp:start func_L01_00487508 */
extern s32 gadget_page_items[2];
/* Returns the item at a column and row of the gadget page's grid (five columns). */
s32 gadget_page_item_at(s32 column, s32 row) {
    return gadget_page_items[column + row * 5];
}
/* localdecomp:end func_L01_00487508 */

/* localdecomp:start func_L01_00487528 */
/* Returns the slot number of a column and row in the gadget page's five-column grid. */
s32 gadget_page_slot_index(s32 column, s32 row) {
    return column + row * 5;
}
/* localdecomp:end func_L01_00487528 */

/* localdecomp:start func_L01_00487538 */

extern s32 gadget_page_items[2];
extern u8 item_weapon_rows[];
extern Entry_00483CD8 weapon_table_l01[];
extern s32 gadget_page_icon_id(s32);
extern s32 gui_element_set_sprite(s32, s32);

/* Gives each of the nine gadget page icons the sprite of its item's current weapon table row. */
void gadget_page_icons_refresh(void)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        gui_element_set_sprite(gadget_page_icon_id(i), (&weapon_table_l01[item_weapon_rows[gadget_page_items[i]]])->x38);
    }
}
/* localdecomp:end func_L01_00487538 */

/* localdecomp:start func_L01_004875C8 */
extern s32 gadget_page_items[2];
/* Returns the gadget page slot (0 to 8) that holds the item, or -1. */
s32 gadget_page_slot_of_item(s32 item) {
    s32 i;
    s32 *items = &(*(s32 *)&gadget_page_items);
    for (i = 0; i < 9; i++) {
        if (items[i] == item) return i;
    }
    return -1;
}
/* localdecomp:end func_L01_004875C8 */

/* localdecomp:start func_L01_004875F8 */
extern f32 gadget_page_grid_x;
extern f32 gadget_page_grid_y;
extern f32 gadget_page_cell_spacing_x;
extern f32 gadget_page_cell_spacing_y;
extern s32 gadget_page_cursor_column;
extern s32 gadget_page_cursor_row;
extern void gui_element_set_position(s32, f32, f32);

/* Moves the gadget page's cursor element (0xF0002) over the selected cell; rows after the first
   are shifted half a cell to the right. */
void gadget_page_cursor_place(void) {
    f32 row_offset = 0.0f;
    if (gadget_page_cursor_row > 0) {
        row_offset = gadget_page_cell_spacing_x * 0.5f;
    }
    gui_element_set_position(0xF0002, gadget_page_grid_x + row_offset + (f32)gadget_page_cursor_column * gadget_page_cell_spacing_x, gadget_page_grid_y + (f32)gadget_page_cursor_row * gadget_page_cell_spacing_y);
}
/* localdecomp:end func_L01_004875F8 */

/* localdecomp:start func_L01_00487670 */
typedef struct {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x36];
    s16 h3E;
    u8 pad40[0xB0];
} GadgetPageTextRow;

extern s32 gadget_page_cursor_column_00487670;
extern s32 gadget_page_cursor_row_00487670;
extern s32 D_L01_001D8718_00487670[2];
extern s32 D_L01_001D8770_00487670;
extern char D_L01_001D8778_00487670[];
extern char D_L01_001D8780_00487670[];
extern char D_L01_001D8788_00487670[];
extern char gadget_page_name_text[];
extern char gadget_page_description_text[];
extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern GadgetPageTextRow weapon_table_l01_00487670[];
extern s32 gadget_page_item_at_00487670(s32, s32);
extern s32 gadget_page_slot_index_00487670(s32, s32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_sprite_00487670(s32, s32);
extern s32 gui_element_set_visible_00487670(s32, s32);
extern void gui_textbox_restart(s32);

/* Updates the gadget page's text panel and preview images for the selected item; an item that is
   not owned gets placeholder text. A change of selection also resets element 0xF0008. */
void gadget_page_info_update(void) {
    s32 item = gadget_page_item_at_00487670(gadget_page_cursor_column_00487670, gadget_page_cursor_row_00487670);
    if (item_owned[item] != 0) {
        libc_sprintf(gadget_page_name_text, D_L01_001D8778_00487670, text_get(((GadgetPageTextRow *)(item_weapon_rows[item] * 0xF0 + (u8 *)weapon_table_l01_00487670))->x4));
        libc_sprintf(gadget_page_description_text, D_L01_001D8778_00487670, text_get(weapon_table_l01_00487670[item_weapon_rows[item]].h3E));
        gui_element_set_sprite_00487670(0xF000B, D_L01_001D8718_00487670[gadget_page_slot_index_00487670(gadget_page_cursor_column_00487670, gadget_page_cursor_row_00487670)] + 1);
        gui_element_set_sprite_00487670(0xF000D, D_L01_001D8718_00487670[gadget_page_slot_index_00487670(gadget_page_cursor_column_00487670, gadget_page_cursor_row_00487670)] + 1);
        gui_element_set_visible_00487670(0xF000B, 1);
        gui_element_set_visible_00487670(0xF000D, 1);
    } else {
        libc_sprintf(gadget_page_name_text, D_L01_001D8780_00487670);
        libc_sprintf(gadget_page_description_text, D_L01_001D8788_00487670);
        gui_element_set_sprite_00487670(0xF000B, 3);
        gui_element_set_sprite_00487670(0xF000D, 3);
    }
    if (D_L01_001D8770_00487670 != item) {
        gui_textbox_restart(0xF0008);
    }
    D_L01_001D8770_00487670 = item;
}
/* localdecomp:end func_L01_00487670 */

/* localdecomp:start func_L01_00487840 */
extern s32 gadget_page_items[2];
extern u8 item_owned[];
extern s32 gadget_page_icon_id(s32);
extern void gui_element_set_flags(s32, s32, s32);

/* Shows the gadget page icons of the items the player owns and hides the others. */
void gadget_page_icons_show_owned(void)
{
    s32 i;
    s32 *item = gadget_page_items;

    for (i = 0; i < 9; i++) {
        s32 icon_id = gadget_page_icon_id(i);
        if (item_owned[*item++]) {
            gui_element_set_flags(icon_id, 1, 1);
        } else {
            gui_element_set_flags(icon_id, 1, 0);
        }
    }
}
/* localdecomp:end func_L01_00487840 */

/* localdecomp:start func_L01_004878D0 */
extern s16 D_001A7464[];
extern s32 gadget_page_slot_of_item(s32 a0);
extern s32 gadget_page_icon_id(s32 a0);
extern void gui_element_set_colour_004878D0(s32 a0, u32 a1);
/* While D_001A7464 is nonzero, greys out the icons of items 2 and 3 on the gadget page. */
void gadget_page_pack_icons_grey(void) {
    if (D_001A7464[0] != 0) {
        gui_element_set_colour_004878D0(gadget_page_icon_id(gadget_page_slot_of_item(3)), 0x80808080);
        gui_element_set_colour_004878D0(gadget_page_icon_id(gadget_page_slot_of_item(2)), 0x80808080);
    }
}
/* localdecomp:end func_L01_004878D0 */

/* localdecomp:start func_L01_00487930 */
extern void func_L01_0047EC88(void);
extern void gadget_page_icons_show_owned(void);
extern void gui_highlight_step_pulse(void);
extern void gui_highlight_apply_pulse(s32);
extern void gadget_page_info_update(void);
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);
extern s32 level_sound_play(s32, s32, s32);
extern s32 pause_menu_main_screen(void);
extern s32 gadget_page_cursor_column;
extern s32 gadget_page_cursor_row;
extern s32 gadget_page_items[2];
extern s32 gui_element_set_colour(s32, u32);
extern s32 gadget_page_item_at(s32, s32);
extern s32 gadget_page_slot_index(s32, s32);
extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern s16 D_001A7464[];
extern Entry_00483CD8 weapon_table_l01[];
extern int pause_menu_selected_item(int);
extern void pause_menu_select_item(s32);
extern s32 weapon_menu_screen(void);
extern s32 pause_menu_quick_select_screen(void);
extern void func_L01_0047EDB0_00487930(s32, s32);
extern void gadget_page_cursor_place(void);
extern s32 gui_element_set_visible(s32, s32);
extern void gadget_page_pack_icons_grey(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");

typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padC[0xF0 - 0xC];
} GadgetPageEquipRow;

/* Per-frame update of the gadget page: handles leaving or changing page, moving the cursor and
   equipping the selected item, then recolors the icons to show which items are equipped. */
void gadget_page_update(s32 screen) {
    s32 pressed;
    s32 i;
    s32 gear_slot;
    s32 not_equipped;

    func_L01_0047EC88();
    gadget_page_icons_show_owned();
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0xF0002);
    gadget_page_info_update();
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 0x800) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    } else if (pressed & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(screen);
    } else if (pressed & 0x1000) {
        level_sound_play(3, 0, 0);
        if (gadget_page_cursor_column == 4 && gadget_page_cursor_row == 0) {
            gadget_page_cursor_row = 1;
            gadget_page_cursor_column = 3;
        } else {
            gadget_page_cursor_row = (gadget_page_cursor_row + 1) % 2;
        }
        gui_element_set_colour(0xF0002, 0x402299DE);
    } else if (pressed & 0x4000) {
        level_sound_play(3, 0, 0);
        if (gadget_page_cursor_column == 4 && gadget_page_cursor_row == 0) {
            gadget_page_cursor_row = 1;
            gadget_page_cursor_column = 3;
        } else {
            gadget_page_cursor_row = (gadget_page_cursor_row + 1) % 2;
        }
        gui_element_set_colour(0xF0002, 0x402299DE);
    } else if (pressed & 0x8000) {
        level_sound_play(3, 0, 0);
        if (gadget_page_cursor_row > 0) {
            gadget_page_cursor_column = (gadget_page_cursor_column + 3) % 4;
        } else {
            gadget_page_cursor_column = (gadget_page_cursor_column + 4) % 5;
        }
        gui_element_set_colour(0xF0002, 0x402299DE);
    } else if (pressed & 0x2000) {
        level_sound_play(3, 0, 0);
        if (gadget_page_cursor_row > 0) {
            gadget_page_cursor_column = (gadget_page_cursor_column + 1) % 4;
        } else {
            gadget_page_cursor_column = (gadget_page_cursor_column + 1) % 5;
        }
        gui_element_set_colour(0xF0002, 0x402299DE);
    } else if (pressed & 0x40) {
        s32 item = gadget_page_item_at(gadget_page_cursor_column, gadget_page_cursor_row);
        s32 can_equip = item_owned[item] && !(item == 2 || item == 3);
        s32 can_equip_pack = (item == 2 || item == 3) && D_001A7464[0] == 0;
        if (can_equip | can_equip_pack) {
            s32 selected;
            level_sound_play(4, 0, 0);
            selected = gadget_page_item_at(gadget_page_cursor_column, gadget_page_cursor_row);
            if (((GadgetPageEquipRow *)&weapon_table_l01[item_weapon_rows[selected]])->x8 == 1 && pause_menu_selected_item(1) == selected) {
                pause_menu_select_item(0x1C);
            } else {
                pause_menu_select_item(selected);
            }
        } else {
            level_sound_play(5, 0, 0);
        }
    } else if (pressed & 0x1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(weapon_menu_screen());
        gui_screen_set_stopped(screen);
    } else if (pressed & 0x2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_quick_select_screen());
        gui_screen_set_stopped(screen);
    }
    func_L01_0047EDB0_00487930(gadget_page_item_at(gadget_page_cursor_column, gadget_page_cursor_row), *(s32 *)(hero_pad + 0x1C4));
    gadget_page_cursor_place();
    for (i = 0; i < 9; i++) {
        not_equipped = 1;
        for (gear_slot = 0; not_equipped && gear_slot < 4; gear_slot++) {
            if (pause_menu_selected_item(gear_slot) == gadget_page_items[i]) {
                not_equipped = 0;
            }
        }
        if (not_equipped) {
            gui_element_set_colour(i + 0xF001B, 0x8066CCFF);
            gui_element_set_visible(i + 0xF0026, 0);
        } else {
            gui_element_set_visible(i + 0xF0026, 1);
        }
    }
    gui_element_set_colour(gadget_page_slot_index(gadget_page_cursor_column, gadget_page_cursor_row) + 0xF001B, 0x80FFFFFF);
    gadget_page_pack_icons_grey();
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00487930 */

/* localdecomp:start func_L01_00487DF8 */
extern Obj *image_loader_get(s32);
extern s32 D_L01_001D86D8;
extern s32 D_L01_001D86E0;
extern void buffer_pool_release(s32 a0);
extern void disc_read_update(s32 a0);
extern void gui_slot_release(s32 a0);
/* Exit handler of the gadget page: frees its image buffers, calls the release method of both
   image loaders and releases its GUI slots. */
void gadget_page_stop(void) {
    Obj_484598 *loader;
    buffer_pool_release(D_L01_001D86D8);
    buffer_pool_release(D_L01_001D86E0);
    loader = ((Obj_484598 * (*)(s32 a0))image_loader_get)(0);
    loader->vt->fn(loader);
    loader = ((Obj_484598 * (*)(s32 a0))image_loader_get)(1);
    loader->vt->fn(loader);
    disc_read_update(1);
    gui_slot_release(16);
    gui_slot_release(19);
}
/* localdecomp:end func_L01_00487DF8 */

/* localdecomp:start func_L01_00487E70 */
extern void pause_menu_screen_draw_empty();

/* Gadget page screen callback that forwards to the shared handler `pause_menu_screen_draw_empty`. */
void gadget_page_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00487E70 */

/* localdecomp:start func_L01_00487E90 */
extern void pause_menu_screen_post_draw();

/* Gadget page screen callback that forwards to the shared handler `pause_menu_screen_post_draw`. */
void gadget_page_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00487E90 */

/* localdecomp:start func_L01_00487EB0 */
extern s32 pause_menu_gadget_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gadget_page_record_ready;
extern s32 gadget_page_record[2];
extern void gadget_page_build();
extern void gadget_page_stop();
extern void gadget_page_update();
extern void gadget_page_pre_draw_00487EB0(void);
extern void gadget_page_post_draw_00487EB0();
/* Returns the gadget page's screen record, registering its callbacks the first time. */
s32 pause_menu_gadget_screen(void) {
    if (gadget_page_record_ready == 0) {
        gui_screen_init(gadget_page_record, (s32)gadget_page_build, (s32)gadget_page_stop, (s32)gadget_page_update, (s32)gadget_page_pre_draw_00487EB0, (s32)gadget_page_post_draw_00487EB0);
        gadget_page_record_ready = 1;
    }
    return (s32)gadget_page_record;
}
/* localdecomp:end func_L01_00487EB0 */

/* localdecomp:start func_L01_00487F08 */
/* Runs two empty loops and does nothing else. */
void func_L01_00487F08(void) {
    s32 i;
    for (i = 0; i <= 20; i++) {
    }
    for (i = 0; i <= 7; i++) {
    }
}
/* localdecomp:end func_L01_00487F08 */

/* localdecomp:start func_L01_00487F50 */
/* Copies 8 words; used for one ring of the quick select. */
void quick_select_ring_copy(s32 *src, s32 *dst) {
    s32 i;
    for (i = 7; i >= 0; i--) {
        *dst++ = *src++;
    }
}
/* localdecomp:end func_L01_00487F50 */

/* localdecomp:start func_L01_00487F78 */
extern s32 quick_select_weapon_grid[];
extern s32 quick_select_gadget_grid[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D88F0, 8");

/* Returns the item in a cell of the quick select page: grid 0 is the weapon grid (four rows,
   stored column by column), grid 1 the gadget grid (two rows); any other grid gives 0. */
s32 quick_select_item_at(s32 grid, s32 column, s32 row) {
    s32 index;
    switch (grid) {
    case 0:
        index = column * 4 + row;
        return quick_select_weapon_grid[index];
    case 1:
        index = column * 2 + row;
        return quick_select_gadget_grid[index];
    }
    return 0;
}
/* localdecomp:end func_L01_00487F78 */

/* localdecomp:start func_L01_00487FC8 */
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8_00487FC8;

extern s32 gui_element_set_colour_00487FC8(s32, u32);
extern s32 gui_element_set_sprite_00487FC8(s32, s32);
extern void gui_element_set_flags_00487FC8(s32, s32, s32);
extern Entry_00483CD8 weapon_table_l01_00487FC8[];
extern s32 quick_select_edit_ring_00487FC8;
extern s32 quick_select_edit_cursor_00487FC8;
extern s32 quick_select_edit_ring0_items_00487FC8[2];
extern s32 quick_select_edit_ring1_items_00487FC8[2];
extern u8 item_weapon_rows[];

/* Updates the eight icons of the quick select ring being edited: the slot under the ring cursor
   is drawn bright, and empty slots are hidden. */
void quick_l01_select_ring_draw(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (i == quick_select_edit_cursor_00487FC8) {
            gui_element_set_colour_00487FC8(0x19007B + i, 0x80FFFFFF);
        } else {
            gui_element_set_colour_00487FC8(0x19007B + i, 0x706EC8FF);
        }
        switch (quick_select_edit_ring_00487FC8) {
        case 0:
            if (quick_select_edit_ring0_items_00487FC8[i] != 0) {
                gui_element_set_flags_00487FC8(0x19007B + i, 1, 1);
                ((void (*)(s32, s32))gui_element_set_sprite_00487FC8)(0x19007B + i, ((E_4848A8_00487FC8 *)(item_weapon_rows[quick_select_edit_ring0_items_00487FC8[i]] * 240 + (s32)((E_4848A8_00487FC8 *)&weapon_table_l01_00487FC8)))->h38);
            } else {
                gui_element_set_flags_00487FC8(0x19007B + i, 1, 0);
            }
            break;
        case 1:
            if (quick_select_edit_ring1_items_00487FC8[i] != 0) {
                gui_element_set_flags_00487FC8(0x19007B + i, 1, 1);
                ((void (*)(s32, s32))gui_element_set_sprite_00487FC8)(0x19007B + i, ((E_4848A8_00487FC8 *)(item_weapon_rows[quick_select_edit_ring1_items_00487FC8[i]] * 240 + (s32)((E_4848A8_00487FC8 *)&weapon_table_l01_00487FC8)))->h38);
            } else {
                gui_element_set_flags_00487FC8(0x19007B + i, 1, 0);
            }
            break;
        }
    }
}
/* localdecomp:end func_L01_00487FC8 */

/* localdecomp:start func_L01_00488108 */
extern s32 gui_element_set_sprite(s32, s32);
extern Entry_00483CD8 weapon_table_l01[];
extern s32 quick_select_edit_ring;
extern s32 quick_select_edit_cursor;
extern s32 quick_select_edit_ring0_items[2];
extern s32 quick_select_edit_ring1_items[2];
extern u8 item_weapon_rows[];
extern void gui_element_set_flags(s32, s32, s32);
/* Shows in element 0x190083 the icon of the item under the ring cursor, or hides it for an empty
   slot. */
void quick_select_cursor_icon_update(void) {
    s32 item;
    switch (quick_select_edit_ring) {
    case 0:
        item = quick_select_edit_ring0_items[quick_select_edit_cursor];
        if (item != 0) {
            gui_element_set_flags(0x190083, 1, 1);
            ((void (*)(s32, s32))gui_element_set_sprite)(0x190083, ((QuickSelectIconRow *)(item_weapon_rows[item] * 240 + (s32)((QuickSelectIconRow *)&weapon_table_l01)))->h38);
        } else {
            gui_element_set_flags(0x190083, 1, 0);
        }
        break;
    case 1:
        item = quick_select_edit_ring1_items[quick_select_edit_cursor];
        if (item != 0) {
            gui_element_set_flags(0x190083, 1, 1);
            ((void (*)(s32, s32))gui_element_set_sprite)(0x190083, ((QuickSelectIconRow *)(item_weapon_rows[item] * 240 + (s32)((QuickSelectIconRow *)&weapon_table_l01)))->h38);
        } else {
            gui_element_set_flags(0x190083, 1, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_00488108 */

/* localdecomp:start func_L01_004881F0 */
/* Returns the element id of a cell (base + column + row * 5) in a grid of 5 columns and 4 rows,
   or 0 outside it. */
u8 *grid_5x4_id(u8 *base, s32 column, s32 row) {
    if (row < 4 && column < 5) {
        return base + row * 5 + column;
    }
    return 0;
}
/* localdecomp:end func_L01_004881F0 */

/* localdecomp:start func_L01_00488220 */
/* Returns the element id of a cell (base + column + row * 4) in a grid of 4 columns and 2 rows,
   or 0 outside it. */
u8 *grid_4x2_id(u8 *base, s32 column, s32 row) {
    if (row < 2 && column < 4) {
        return base + column + row * 4;
    }
    return 0;
}
/* localdecomp:end func_L01_00488220 */
