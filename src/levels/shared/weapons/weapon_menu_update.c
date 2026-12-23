#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_update.h"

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
extern WeaponMenuCell weapon_menu_grid[];
extern u8 item_weapon_rows[];
extern s32 weapon_menu_element_id(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 weapon_menu_row;
extern s32 weapon_menu_column;
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern u8 item_owned[];
extern int weapon_menu_item_at(int, int);

/* localdecomp:start func_L01_004863D8 */
extern void func_L01_0047EC88(void);
extern void gui_highlight_step_pulse(void);
extern void gui_highlight_apply_pulse(s32);
extern void weapon_menu_page(void);
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);
extern s32 level_sound_play(s32, s32, s32);
extern s32 pause_menu_main_screen(void);
extern u8 weapon_menu_dirty;
extern s32 weapon_menu_column;
extern s32 weapon_menu_row;
extern s32 weapon_menu_shown_column;
extern s32 weapon_menu_shown_row;
extern f32 weapon_menu_icon_x;
extern f32 weapon_menu_icon_step;
extern f32 weapon_menu_top_icon_y;
extern f32 weapon_menu_bottom_icon_y;
__asm__(".extern D_L01_001D8558, 1");
__asm__(".extern D_L01_001D855C, 4");
__asm__(".extern D_L01_001D8560, 4");
__asm__(".extern D_L01_001D8564, 4");
__asm__(".extern D_L01_001D8568, 4");
__asm__(".extern D_L01_001D85AC, 4");
__asm__(".extern D_L01_001D85B0, 4");
__asm__(".extern D_L01_001D85B4, 4");
__asm__(".extern D_L01_001D85B8, 4");
extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern WeaponMenuCell weapon_menu_grid[];
extern s32 gui_element_set_colour(s32, u32);
extern void pause_menu_select_item(s32);
extern s32 mission_screen_get(void);
extern s32 pause_menu_gadget_screen(void);
extern void func_L01_0047EDB0_004863D8(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern int gui_textbox_restart(int);
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");

typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xF0 - 2];
} WeaponMenuLevelRow;
typedef struct {
    s32 f0;
    u8 pad4[0x20];
    s32 level_images[8];
} WeaponMenuImageRow;
extern WeaponMenuLevelRow weapon_table_l01[];
extern WeaponMenuImageRow weapon_menu_grid_004863D8[];

/* Update callback of the weapon menu: handles closing and switching pages, moves the cursor
   around the 10 by 2 grid, selects an owned weapon to equip, and refreshes the bars, markers,
   highlight, info panel and description picture. */
void weapon_menu_update(s32 screen) {
    s32 pressed;
    s32 column;
    s32 row;
    s32 item;

    func_L01_0047EC88();
    weapon_menu_show_owned_icons();
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0xE000B);
    weapon_menu_page();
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
        weapon_menu_dirty = 1;
        weapon_menu_row = (weapon_menu_row + 1) % 2;
    } else if (pressed & 0x4000) {
        level_sound_play(3, 0, 0);
        weapon_menu_dirty = 1;
        weapon_menu_row = (weapon_menu_row + 1) % 2;
    } else if (pressed & 0x8000) {
        level_sound_play(3, 0, 0);
        weapon_menu_dirty = 1;
        weapon_menu_column = (weapon_menu_column + 9) % 10;
    } else if (pressed & 0x2000) {
        level_sound_play(3, 0, 0);
        weapon_menu_dirty = 1;
        weapon_menu_column = (weapon_menu_column + 1) % 10;
    } else if (pressed & 0x40) {
        item = weapon_menu_item_at(weapon_menu_column, weapon_menu_row);
        if (item_owned[item]) {
            level_sound_play(4, 0, 0);
            pause_menu_select_item(weapon_menu_item_at(weapon_menu_column, weapon_menu_row));
        } else {
            level_sound_play(5, 0, 0);
        }
    } else if (pressed & 0x1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(mission_screen_get());
        gui_screen_set_stopped(screen);
    } else if (pressed & 0x2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_gadget_screen());
        gui_screen_set_stopped(screen);
    }
    func_L01_0047EDB0_004863D8(weapon_menu_item_at(weapon_menu_column, weapon_menu_row), *(s32 *)(hero_pad + 0x1C4));
    weapon_menu_move_cursor();
    weapon_menu_draw_xp_bar();
    weapon_menu_draw_icon_xp_bars();
    for (column = 0; column < 10; column++) {
        for (row = 0; row < 2; row++) {
            if (weapon_menu_item_is_equipped(column, row)) {
                f32 x = weapon_menu_icon_x + weapon_menu_icon_step * (f32)column + 0.001953f;
                f32 y;
                if (row != 0) {
                    y = weapon_menu_bottom_icon_y - 0.002404f;
                } else {
                    y = weapon_menu_top_icon_y;
                }
                gui_element_set_position(0xE0013, x, y - 0.004808f);
            }
        }
    }
    if (weapon_menu_shown_column != weapon_menu_column || weapon_menu_shown_row != weapon_menu_row) {
        if (weapon_menu_shown_column >= 0 && weapon_menu_shown_row >= 0) {
            gui_element_set_colour(weapon_menu_element_id(weapon_menu_grid_index(weapon_menu_shown_column, weapon_menu_shown_row), 0xE002D, 0xE0038), 0x8066CCFF);
        }
        gui_element_set_colour(weapon_menu_element_id(weapon_menu_grid_index(weapon_menu_column, weapon_menu_row), 0xE002D, 0xE0038), 0x80FFFFFF);
        weapon_menu_shown_column = weapon_menu_column;
        weapon_menu_shown_row = weapon_menu_row;
    }
    if (weapon_menu_dirty) {
        item = weapon_menu_item_at(weapon_menu_column, weapon_menu_row);
        weapon_menu_dirty = 0;
        gui_element_set_colour(0xE000B, 0x402299DE);
        weapon_menu_page();
        gui_textbox_restart(0xE0008);
        if (item_owned[item]) {
            gui_element_set_visible(0xE0012, 1);
            gui_element_set_sprite(0xE0012, weapon_menu_grid_004863D8[weapon_menu_grid_index(weapon_menu_column, weapon_menu_row)].level_images[((WeaponMenuLevelRow *)(item_weapon_rows[item] * 0xF0 + (u8 *)weapon_table_l01))->level] + 1);
        } else {
            gui_element_set_visible(0xE0012, 1);
            gui_element_set_sprite(0xE0012, 0x65);
        }
    }
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_004863D8 */
