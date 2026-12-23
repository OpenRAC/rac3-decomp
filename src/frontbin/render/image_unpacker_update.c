#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/image_unpacker_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void wad_decompress(u8 *, u32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
void wad_decompress(u8 *, u32);

/* localdecomp:start func_003B4680 */
/* Returns 1. */
s32 func_003B4680(void) {
    return 1;
}
/* localdecomp:end func_003B4680 */

/* localdecomp:start func_003B4688 */
/* Decompresses the unpacker's source into its destination buffer and marks it ready (state 2);
   without a source it goes back to state 1. Returns 1. */
s32 image_unpacker_update(s32 *unpacker) {
    s32 state = 1;
    if (unpacker[3] != 0) {
        if (unpacker[4] != 0) {
            wad_decompress((u8 *)unpacker[3], unpacker[4]);
        }
        state = 2;
    }
    unpacker[0] = state;
    return 1;
}
/* localdecomp:end func_003B4688 */

/* localdecomp:start func_003B46D8 */
/* Returns the unpacker's image data: the destination buffer if it has one, else the source. */
s32 image_unpacker_data(s32 *unpacker) {
    if (unpacker[4] != 0) {
        return unpacker[4];
    }
    return unpacker[3];
}
/* localdecomp:end func_003B46D8 */

/* localdecomp:start func_003B46F8 */
/* Returns 1. */
s32 func_003B46F8(void) {
    return 1;
}
/* localdecomp:end func_003B46F8 */

/* localdecomp:start func_003B4700 */
/* Returns 2. */
s32 func_003B4700(void) {
    return 2;
}
/* localdecomp:end func_003B4700 */

/* localdecomp:start func_003B4708 */
/* Returns 0. */
s32 func_003B4708(void) {
    return 0;
}
/* localdecomp:end func_003B4708 */

/* localdecomp:start func_003B4710 */
/* Returns 1. */
s32 func_003B4710(void) {
    return 1;
}
/* localdecomp:end func_003B4710 */

LINKER_REMNANT("asm/remnants", func_003B4718);

/* localdecomp:start func_003B4720 */
/* Returns 0. */
s32 func_003B4720(void) {
    return 0;
}
/* localdecomp:end func_003B4720 */

/* localdecomp:start func_003B4728 */
/* Returns 1. */
s32 func_003B4728(void) {
    return 1;
}
/* localdecomp:end func_003B4728 */

/* localdecomp:start func_003B4730 */
/* Returns 0. */
s32 func_003B4730(void) {
    return 0;
}
/* localdecomp:end func_003B4730 */

/* localdecomp:start func_003B4738 */
/* Returns 0. */
s32 func_003B4738(void) {
    return 0;
}
/* localdecomp:end func_003B4738 */

/* localdecomp:start func_003B4740 */
/* Returns 0. */
s32 func_003B4740(void) {
    return 0;
}
/* localdecomp:end func_003B4740 */

/* localdecomp:start func_003B4748 */
/* Returns 1. */
s32 func_003B4748(void) {
    return 1;
}
/* localdecomp:end func_003B4748 */

/* localdecomp:start func_003B4750 */
extern void exec_disc_program(s32, s32);
 
/* Main menu action that calls `exec_disc_program`, which probably launches another program. */
void menu_action_exec_program(void) {
    exec_disc_program(0, 0);
}
/* localdecomp:end func_003B4750 */

/* localdecomp:start func_003B4770 */
extern void func_003BB7B0(s32);
extern void card_set_buffer(void *);
extern void save_screen_set_mode(s32);
extern s32 save_screen_gui_get(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern void gui_screen_stop(void *p);
extern u8 save_screen_buffer[];
/* Main menu action for a new game: opens the save slot screen in mode 2, with `save_screen_buffer` as the
   card buffer. */
void main_menu_new_game(void) {
    func_003BB7B0(1);
    card_set_buffer(save_screen_buffer);
    save_screen_set_mode(2);
    gui_screen_queue_next(save_screen_gui_get());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B4770 */

/* localdecomp:start func_003B47C0 */
extern void func_003BB7B0(s32);
extern void save_screen_set_mode(s32);
extern s32 save_screen_gui_get(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern void gui_screen_stop(void *p);
/* Main menu action for loading: opens the save slot screen in load mode. */
void main_menu_load_game(void) {
    save_screen_set_mode(1);
    func_003BB7B0(1);
    gui_screen_queue_next(save_screen_gui_get());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B47C0 */

/* localdecomp:start func_003B4808 */
extern s32 options_screen(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();   /* no prototype: `main_menu_screen_get_with_arg` passes an arg */
extern void gui_screen_stop(void *p);
 
/* Main menu action that switches to the options screen. */
void main_menu_options(void) {
    gui_screen_queue_next(options_screen());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B4808 */

/* localdecomp:start func_003B4840 */
extern u8 popup_queue[];
extern s32 popup_queue_push();
extern s32 popup_queue_show_next(void *);
/* Main menu action that queues entry 0x2B and asks for the game mode that plays it (probably a
   movie). */
void main_menu_movie_play(void) {
    popup_queue_push(popup_queue, 0x2B);
    popup_queue_show_next(popup_queue);
}
/* localdecomp:end func_003B4840 */
