#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_page.h"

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
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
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
extern u8 item_weapon_rows[];
extern s32 weapon_menu_row;
extern s32 weapon_menu_column;

/* localdecomp:start func_L01_00485D00 */
typedef struct {
    u8 x0;
    u8 level;
    u8 pad2[2];
    s32 name_text_id;
    u8 pad8[0x60];
    s32 xp_to_leave;
    u8 pad6C[0x1E];
    u16 max_ammo;
    u8 pad8C[0x64];
} WeaponMenuInfoRow;
typedef struct {
    s32 x0;
    s32 level_text_ids[16];
} WeaponMenuCellText;

__asm__(".extern D_L01_001D855C, 4");
__asm__(".extern D_L01_001D8560, 4");
extern WeaponMenuInfoRow weapon_table_l01[];
extern WeaponMenuCellText weapon_menu_grid[];
extern s32 weapon_menu_column;
extern s32 weapon_menu_row;
extern u8 item_weapon_rows[];
extern u8 item_owned[];
extern s32 item_xp[];
extern s32 item_ammo[];
extern char weapon_menu_name_text[];
extern char weapon_menu_description_text[];
extern char weapon_menu_ammo_text[] __attribute__((section(".sdata")));
extern char weapon_menu_level_text[] __attribute__((section(".sdata")));
extern char weapon_menu_damage_text[] __attribute__((section(".sdata")));
extern char weapon_menu_xp_text[] __attribute__((section(".sdata")));
extern char weapon_menu_string_format[];
extern char weapon_menu_ammo_format[];
extern char weapon_menu_level_format[];
extern char weapon_menu_damage_format[];
extern char weapon_menu_xp_format[];
extern char weapon_menu_xp_max_format[];
extern char weapon_menu_unowned_name[];
extern char weapon_menu_unowned_ammo_format[];
extern char weapon_menu_unowned_level_format[];
extern char weapon_menu_unowned_damage_format[];
extern char weapon_menu_unowned_xp_format[];

extern int weapon_menu_item_at(int, int);
extern s32 weapon_menu_grid_index(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 weapon_set_level(s32, s32);
extern s32 weapon_menu_damage_stat(s32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_size(s32, f32, f32);

/* Fills the weapon menu's info panel for the selected cell: name, ammo, level, strength,
   experience towards the next level and the description for that level. An item not owned gets
   placeholder text. */
void weapon_menu_page(void) {
    s32 item;
    s32 level_xp;
    s32 level;
    s32 xp_into_level;
    WeaponMenuInfoRow *row;

    level_xp = 0;
    item = weapon_menu_item_at(weapon_menu_column, weapon_menu_row);
    gui_element_set_visible(0xE0058, 0);
    gui_element_set_visible(0xE0059, 0);
    gui_element_set_visible(0xE005A, 0);
    if (item_owned[item] != 0) {
        if ((&weapon_table_l01[item_weapon_rows[item]])->xp_to_leave > 0) {
            level = (&weapon_table_l01[item_weapon_rows[item]])->level;
            if (level > 0) {
                /* Temporarily drops the weapon a level to read the previous level's experience
                   total. */
                weapon_set_level(item, level - 1);
                level_xp = (&weapon_table_l01[item_weapon_rows[item]])->xp_to_leave;
                weapon_set_level(item, level);
                if (level_xp < 0) {
                    level_xp = 0;
                }
            }
        }
        switch ((&weapon_table_l01[item_weapon_rows[item]])->level) {
        case 6:
            gui_element_set_visible(0xE0059, 1);
            break;
        case 5:
            gui_element_set_visible(0xE0058, 1);
            break;
        case 7:
            gui_element_set_visible(0xE005A, 1);
            break;
        }
        xp_into_level = (item_xp[item] >> 5) - level_xp;
        level_xp = (&weapon_table_l01[item_weapon_rows[item]])->xp_to_leave - level_xp;
        libc_sprintf(weapon_menu_name_text, weapon_menu_string_format, text_get((&weapon_table_l01[item_weapon_rows[item]])->name_text_id));
        libc_sprintf(weapon_menu_ammo_text, weapon_menu_ammo_format, text_get(0x178), item_ammo[item], (&weapon_table_l01[item_weapon_rows[item]])->max_ammo);
        libc_sprintf(weapon_menu_level_text, weapon_menu_level_format, text_get(0xBF5), (&weapon_table_l01[item_weapon_rows[item]])->level + 1);
        libc_sprintf(weapon_menu_damage_text, weapon_menu_damage_format, text_get(0x1604), weapon_menu_damage_stat(item));
        if (level_xp > 0) {
            if (level_xp >= 10000) {
                gui_element_set_size(0xE0007, 0.9f, 1.0f);
            } else {
                gui_element_set_size(0xE0007, 1.0f, 1.0f);
            }
            libc_sprintf(weapon_menu_xp_text, weapon_menu_xp_format, text_get(0x1605), xp_into_level, level_xp);
        } else {
            libc_sprintf(weapon_menu_xp_text, weapon_menu_xp_max_format, text_get(0x1605), text_get(0x1606));
        }
        row = &weapon_table_l01[item_weapon_rows[item]];
        libc_sprintf(weapon_menu_description_text, weapon_menu_string_format, text_get(weapon_menu_grid[weapon_menu_grid_index(weapon_menu_column, weapon_menu_row)].level_text_ids[row->level]));
    } else {
        libc_sprintf(weapon_menu_name_text, weapon_menu_unowned_name);
        libc_sprintf(weapon_menu_ammo_text, weapon_menu_unowned_ammo_format, text_get(0x178));
        libc_sprintf(weapon_menu_level_text, weapon_menu_unowned_level_format, text_get(0xBF5));
        libc_sprintf(weapon_menu_damage_text, weapon_menu_unowned_damage_format, text_get(0x1604));
        libc_sprintf(weapon_menu_xp_text, weapon_menu_unowned_xp_format, text_get(0x1605));
        weapon_menu_description_text[0] = 0;
    }
}
/* localdecomp:end func_L01_00485D00 */
