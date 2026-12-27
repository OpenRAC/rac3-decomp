#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_screen.h"
#include "structs/ui_types.h"
#include "structs/weapon.h"

typedef struct Obj Obj;
struct Obj {
    s32 pad;
    WeaponMenuStartObjVt *vt;
};
typedef struct ImageLoaderObject ImageLoaderObject;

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
extern struct WeaponRow weapon_table_l01[];
extern int pause_menu_selected_item(int);

/* Returns 1 when the item at this grid cell is the one chosen for its equip slot. */
s32 weapon_menu_item_is_equipped(int column, int row) {
    int item = weapon_menu_item_at(column, row);

    return pause_menu_selected_item(((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[item] * 0xF0))->slot) == item;
}
/* localdecomp:end func_L01_004869D8 */
