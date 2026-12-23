#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_page_cursor_move.h"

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
} QuickSelectWeaponRow;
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
extern u8 item_weapon_rows[];
extern WeaponIconRow weapon_table_l01[];
extern u8 item_owned[];
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);

/* localdecomp:start func_L01_00489060 */
extern void gui_element_set_position(s32 a, f32 x, f32 y);
extern void gui_element_set_visible_00489060(s32 a, s32 b);
extern s32 quick_select_cursor_grid_00489060;
extern s32 quick_select_cursor_column_00489060;
extern s32 quick_select_cursor_row_00489060;
extern f32 D_L01_001D8890_00489060;
extern f32 D_L01_001D8894_00489060;
extern f32 D_L01_001D8898_00489060;
extern f32 D_L01_001D889C_00489060;
extern f32 D_L01_001D88B0_00489060;
extern f32 D_L01_001D88B4_00489060;
extern f32 D_L01_001D88B8_00489060;
extern f32 D_L01_001D88BC_00489060;
__asm__(".extern D_L01_001D8894_00489060, 16");
__asm__(".extern D_L01_001D889C_00489060, 16");
__asm__(".extern D_L01_001D88B4_00489060, 16");
__asm__(".extern D_L01_001D88BC_00489060, 16");

/* Moves the quick select page's cursor over the selected cell, showing the cursor element of the
   current grid and hiding the other. */
void quick_select_page_cursor_move(void) {
    switch (quick_select_cursor_grid_00489060) {
    case 0:
        gui_element_set_position(0x19000E, D_L01_001D8890_00489060 + (f32)quick_select_cursor_column_00489060 * D_L01_001D8898_00489060, D_L01_001D8894_00489060 + (f32)quick_select_cursor_row_00489060 * D_L01_001D889C_00489060);
        gui_element_set_visible_00489060(0x19000E, 1);
        gui_element_set_visible_00489060(0x19000F, 0);
            break;
    case 1:
        gui_element_set_position(0x19000F, D_L01_001D88B0_00489060 + (f32)quick_select_cursor_column_00489060 * D_L01_001D88B8_00489060, D_L01_001D88B4_00489060 + (f32)quick_select_cursor_row_00489060 * D_L01_001D88BC_00489060);
        gui_element_set_visible_00489060(0x19000F, 1);
        gui_element_set_visible_00489060(0x19000E, 0);
        break;
    }
}
/* localdecomp:end func_L01_00489060 */

/* localdecomp:start func_L01_00489160 */
extern WeaponIconRow weapon_table_l01[];
extern s32 quick_select_item_at(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;
extern char quick_select_ammo_text[8];
extern u8 item_owned[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern char quick_select_title_text[];
extern char quick_select_hint_format[];
extern char quick_select_ammo_line_format[];
extern char quick_select_unowned_title_text[];
extern char quick_select_unowned_ammo_text[];

/* Writes the title and ammo strings for the item under the quick select cursor, with
   placeholders if it is not owned; the ammo line is hidden on the gadget grid. */
void quick_select_item_text_update(void) {
    s32 item = quick_select_item_at(quick_select_cursor_grid, quick_select_cursor_column, quick_select_cursor_row);

    if (quick_select_cursor_grid == 1) {
        gui_element_set_visible(0x190007, 0);
    } else {
        gui_element_set_visible(0x190007, 1);
    }
    if (item_owned[item]) {
        libc_sprintf(quick_select_title_text, quick_select_hint_format, text_get((((QuickSelectWeaponRow *)&weapon_table_l01) + item_weapon_rows[item])->x4));
        libc_sprintf(quick_select_ammo_text, quick_select_ammo_line_format, text_get(376), item_ammo[item], ((QuickSelectWeaponRow *)&weapon_table_l01)[item_weapon_rows[item]].x8A);
    } else {
        libc_sprintf(quick_select_title_text, quick_select_unowned_title_text);
        libc_sprintf(quick_select_ammo_text, quick_select_unowned_ammo_text);
    }
}
/* localdecomp:end func_L01_00489160 */
