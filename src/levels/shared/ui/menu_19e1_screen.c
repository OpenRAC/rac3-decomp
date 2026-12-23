#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_19e1_screen.h"

typedef struct ImageLoader ImageLoader;
typedef struct {
    s32 pad[3];
    void (*fn)(ImageLoader *);
} ImageLoaderVtable;
struct ImageLoader {
    s32 pad;
    ImageLoaderVtable *vt;
};

/* localdecomp:start func_L01_00494F98 */
extern s32 menu_19e1_image_buffer;
extern void gui_slot_release(s32);
extern ImageLoader *image_loader_get(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);
/* Stop callback of the class 0x19E1 screen: releases GUI slots 13, 14 and 20 and the image
   loader, waits for the disc and returns the pooled buffer. */
void menu_19e1_screen_stop(void) {
    ImageLoader *loader;
    gui_slot_release(13);
    gui_slot_release(14);
    gui_slot_release(20);
    loader = image_loader_get(0);
    loader->vt->fn(loader);
    disc_read_update(1);
    buffer_pool_release(menu_19e1_image_buffer);
}
/* localdecomp:end func_L01_00494F98 */

/* localdecomp:start func_L01_00494FF0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the class 0x19E1 screen; the routine it calls is empty. */
void menu_19e1_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00494FF0 */

/* localdecomp:start func_L01_00495010 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the class 0x19E1 screen: runs the pause menu's shared post-draw. */
void menu_19e1_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00495010 */

/* localdecomp:start func_L01_00495030 */
extern s32 menu_19e1_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 menu_19e1_screen_record_ready;
extern s32 menu_19e1_screen_record[2];
extern void menu_19e1_screen_start();
extern void menu_19e1_screen_stop();
extern void menu_19e1_screen_update();
extern void menu_19e1_screen_pre_draw_00495030(void);
extern void menu_19e1_screen_post_draw_00495030();
/* Returns the class 0x19E1 screen record, setting it up with its five callbacks on first use. */
s32 menu_19e1_screen(void) {
    if (menu_19e1_screen_record_ready == 0) {
        gui_screen_init(menu_19e1_screen_record, (s32)menu_19e1_screen_start, (s32)menu_19e1_screen_stop, (s32)menu_19e1_screen_update, (s32)menu_19e1_screen_pre_draw_00495030, (s32)menu_19e1_screen_post_draw_00495030);
        menu_19e1_screen_record_ready = 1;
    }
    return (s32)menu_19e1_screen_record;
}
/* localdecomp:end func_L01_00495030 */
