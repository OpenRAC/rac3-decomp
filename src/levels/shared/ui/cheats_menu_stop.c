#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/cheats_menu_stop.h"
#include "structs/gui.h"

/* declared by functions of L01_0047F220.c, which this file was cut from */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void save_slot_screen_set_mode(s32);

/* localdecomp:start func_L01_004809E8 */
extern s32 gui_slot_release(s32);
extern s32 list_widget_get(s32);
extern s32 list_widget_release(s32);
extern u8 *image_loader_get(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);
extern void clank_texture_load(s32);
extern void mirror_mode_apply(s32);
extern s32 cheats_menu_image_buffer;
extern u8 cheat_clank_texture_on[] __attribute__((section(".sdata")));
extern s32 clank_texture_state[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *unk_04;
} CheatsMenuStopLoader;


/* Stop callback of the options list screen: releases its slots, list, image loader and buffer,
   and reloads Clank's textures if the option at `cheat_clank_texture_on` changed. */
void cheats_menu_stop(void) {
    CheatsMenuStopLoader *loader;
    gui_slot_release(0x10);
    gui_slot_release(0x11);
    list_widget_release(list_widget_get(0));
    loader = image_loader_get(0);
    (((struct ImageLoaderMethods *) loader->unk_04)->disable)(loader);
    disc_read_update(1);
    buffer_pool_release(cheats_menu_image_buffer);
    if (clank_texture_state[0] != cheat_clank_texture_on[0]) {
        clank_texture_load(cheat_clank_texture_on[0]);
    }
    disc_read_update(1);
    mirror_mode_apply(0);
}
/* localdecomp:end func_L01_004809E8 */

/* localdecomp:start func_L01_00480A78 */
extern void pause_menu_screen_draw_empty();

/* First draw callback of the options list screen; only calls an empty function. */
void cheats_menu_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00480A78 */

/* localdecomp:start func_L01_00480A98 */
extern void pause_menu_screen_post_draw();

/* Second draw callback of the options list screen: draws the open popup. */
void cheats_menu_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00480A98 */

/* localdecomp:start func_L01_00480AB8 */
extern s32 cheats_menu_screen(void);

extern s32 cheats_menu_screen_built;
extern s32 cheats_menu_screen_record[2];
extern void cheats_menu_start();
extern void cheats_menu_stop();
extern void cheats_menu_update();
extern void cheats_menu_pre_draw_00480AB8(void);
extern void cheats_menu_post_draw_00480AB8();
/* Returns the options list screen's record, setting up its callbacks on the first call. */
s32 cheats_menu_screen(void) {
    if (cheats_menu_screen_built == 0) {
        gui_screen_init(cheats_menu_screen_record, (s32)cheats_menu_start, (s32)cheats_menu_stop, (s32)cheats_menu_update, (s32)cheats_menu_pre_draw_00480AB8, (s32)cheats_menu_post_draw_00480AB8);
        cheats_menu_screen_built = 1;
    }
    return (s32)cheats_menu_screen_record;
}
/* localdecomp:end func_L01_00480AB8 */

/* localdecomp:start func_L01_00480B10 */
extern s32 save_slot_screen_mode;

/* Stores value in `save_slot_screen_mode`; the callers pass 0, 1 or 3. */
void save_slot_screen_set_mode(s32 value) {
    save_slot_screen_mode = value;
}
/* localdecomp:end func_L01_00480B10 */
