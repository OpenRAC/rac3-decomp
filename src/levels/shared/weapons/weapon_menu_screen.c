#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_screen.h"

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
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u8 item_weapon_rows[];
extern int weapon_menu_item_at(int, int);

/* localdecomp:start func_L01_004868D8 */

extern s32 weapon_menu_buffer;
extern Obj *image_loader_get(s32);
extern void buffer_pool_release(s32);
extern void gui_slot_release(s32);
extern void disc_read_update(s32);

/* Stop callback of the weapon menu: returns its buffer, releases its GUI slots, shuts down the
   image loader and waits for disc reads. */
void weapon_menu_stop(void) {
    Obj *loader;
    buffer_pool_release(weapon_menu_buffer);
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(19);
    loader = image_loader_get(0);
    loader->vt->fn(loader);
    disc_read_update(1);
    disc_read_update(1);
}
/* localdecomp:end func_L01_004868D8 */

/* localdecomp:start func_L01_00486940 */
extern void pause_menu_screen_draw_empty();

/* First draw callback of the weapon menu; only calls an empty function. */
void weapon_menu_draw_first(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00486940 */

/* localdecomp:start func_L01_00486960 */
extern void pause_menu_screen_post_draw();

/* Second draw callback of the weapon menu: draws the open popup. */
void weapon_menu_draw_popup(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00486960 */

/* localdecomp:start func_L01_00486980 */
extern s32 weapon_menu_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 weapon_menu_screen_is_set;
extern s32 weapon_menu_screen_record[2];
extern void weapon_menu_start();
extern void weapon_menu_stop();
extern void weapon_menu_update();
extern void weapon_menu_draw_first_00486980(void);
extern void weapon_menu_draw_popup_00486980();
/* Returns the weapon menu's screen record, setting up its callbacks on the first call. */
s32 weapon_menu_screen(void) {
    if (weapon_menu_screen_is_set == 0) {
        gui_screen_init(weapon_menu_screen_record, (s32)weapon_menu_start, (s32)weapon_menu_stop, (s32)weapon_menu_update, (s32)weapon_menu_draw_first_00486980, (s32)weapon_menu_draw_popup_00486980);
        weapon_menu_screen_is_set = 1;
    }
    return (s32)weapon_menu_screen_record;
}
/* localdecomp:end func_L01_00486980 */

/* localdecomp:start func_L01_004869D8 */
typedef struct {
    u8 pad0[8];
    s32 slot;
    u8 padC[0xF0 - 0xC];
} WeaponEquipSlotRow;
extern WeaponEquipSlotRow weapon_table_l01[];
extern int pause_menu_selected_item(int);

/* Returns 1 when the item at this grid cell is the one chosen for its equip slot. */
s32 weapon_menu_item_is_equipped(int column, int row) {
    int item = weapon_menu_item_at(column, row);

    return pause_menu_selected_item(((WeaponEquipSlotRow *)((u8 *)weapon_table_l01 + item_weapon_rows[item] * 0xF0))->slot) == item;
}
/* localdecomp:end func_L01_004869D8 */
