#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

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
extern u8 item_owned[];
extern s32 gui_element_set_flags(s32, s32, s32);
extern void hud_weapon_xp_bar_set(s32, s32, f32, f32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 quick_select_item_at(s32, s32, s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;

/* localdecomp:start func_L01_004892C0 */
extern s32 quick_select_item_at(s32, s32, s32);
extern s32 text_get(s32);
extern s32 weapon_menu_damage_stat(s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void hud_weapon_xp_bar_set(s32, s32, f32, f32);
extern s32 quick_select_cursor_grid;
extern s32 quick_select_cursor_column;
extern s32 quick_select_cursor_row;
extern u8 item_owned[];
extern char quick_select_stat_text[8];
extern char quick_select_stat_format[];
extern char quick_select_stat_blank_format[];
extern f32 quick_select_info_box_width;
extern f32 quick_select_info_box_height;
extern f32 quick_select_box_corner_height;
__asm__(".extern D_L01_001D8848, 4");
__asm__(".extern D_L01_001D8838, 4");
__asm__(".extern D_L01_001D883C, 4");
__asm__(".extern D_L01_001D8818, 8");
__asm__(".extern D_L01_001D884C, 4");
__asm__(".extern D_L01_001D8850, 4");
__asm__(".extern D_L01_001D8878, 4");

/* Fills the quick select page's extra stat line (text 0x1604 and the figure from
   `weapon_menu_damage_stat`) and draws the progress bar of the selected weapon; both are left blank or
   hidden for gadgets and items not owned. */
void quick_select_stat_line_update(void) {
    s32 item;

    item = quick_select_item_at(quick_select_cursor_grid, quick_select_cursor_column, quick_select_cursor_row);
    if (quick_select_cursor_grid == 0 && item_owned[item] != 0) {
        libc_sprintf(quick_select_stat_text, quick_select_stat_format, text_get(0x1604), weapon_menu_damage_stat(item));
    } else {
        libc_sprintf(quick_select_stat_text, quick_select_stat_blank_format, text_get(0x1604));
    }
    item = quick_select_item_at(0, quick_select_cursor_column, quick_select_cursor_row);
    if (quick_select_cursor_grid == 0 && item_owned[item] != 0) {
        gui_element_set_flags(0x190009, 1, 1);
        hud_weapon_xp_bar_set(item, 0x190009, quick_select_info_box_width - 0.007f, quick_select_info_box_height - quick_select_box_corner_height * 2.0f);
    } else {
        gui_element_set_flags(0x190009, 1, 0);
    }
}
/* localdecomp:end func_L01_004892C0 */
