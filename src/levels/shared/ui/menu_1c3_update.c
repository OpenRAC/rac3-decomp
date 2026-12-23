#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_update.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern void menu_1c3_stop();
extern void menu_1c3_update();

/* localdecomp:start func_L01_0049C950 */
extern s32 func_L01_00498610(s32);
extern void func_L01_004990A8(s32 a, s32 b);
extern void menu_1c3_follow_selection(void);
extern void menu_1c3_handle_input(void *p);

/* Update callback of the menu titled with text 0x1C3: passes the pad's newly pressed buttons to
   the list, follows the selection and handles confirm and back. */
void menu_1c3_update(void *screen) {
    func_L01_004990A8(func_L01_00498610(0), hero_pad[0]->w1C4);
    menu_1c3_follow_selection();
    menu_1c3_handle_input(screen);
}
/* localdecomp:end func_L01_0049C950 */

/* localdecomp:start func_L01_0049C9A0 */
extern s32 gui_slot_release();
extern s32 menu_1c3_unlocked_row_count;
extern void menu_1c3_image_loader_stop(void);
extern s32 disc_read_update(s32);
/* Exit callback of the menu titled with text 0x1C3: frees its GUI slots and image loader, then
   waits for any pending disc read. */
void menu_1c3_stop(void) {
    gui_slot_release(0x10);
    gui_slot_release(0x11);
    if (menu_1c3_unlocked_row_count != 0) {
        gui_slot_release(0x14);
    }
    menu_1c3_image_loader_stop();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049C9A0 */

/* localdecomp:start func_L01_0049C9E8 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_draw_empty`,
   which is empty. */
void menu_1c3_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049C9E8 */

/* localdecomp:start func_L01_0049CA08 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_post_draw`. */
void menu_1c3_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0049CA08 */
