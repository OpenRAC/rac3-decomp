#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/image_unpacker_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
void wad_decompress(u8 *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4A38 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4A38(void) {
    return 1;
}
/* localdecomp:end func_003B4A38 */

/* localdecomp:start func_003B4A40 */
/* Unpacks the job's source (+0xC) to its destination (+0x10) and sets state 2, or state 1 if
   there is no source. Returns 1. */
s32 image_unpacker_update(s32 *job) {
    s32 state = 1;
    if (job[3] != 0) {
        if (job[4] != 0) {
            wad_decompress((u8 *)job[3], job[4]);
        }
        state = 2;
    }
    job[0] = state;
    return 1;
}
/* localdecomp:end func_003B4A40 */

/* localdecomp:start func_003B4A90 */
/* Returns the job's destination (+0x10) if set, else its source (+0xC). */
s32 image_unpacker_data(s32 *job) {
    if (job[4] != 0) {
        return job[4];
    }
    return job[3];
}
/* localdecomp:end func_003B4A90 */

/* localdecomp:start func_003B4AB0 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AB0(void) {
    return 1;
}
/* localdecomp:end func_003B4AB0 */

/* localdecomp:start func_003B4AB8 */
/* Returns 2; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AB8(void) {
    return 2;
}
/* localdecomp:end func_003B4AB8 */

/* localdecomp:start func_003B4AC0 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AC0(void) {
    return 0;
}
/* localdecomp:end func_003B4AC0 */

/* localdecomp:start func_003B4AC8 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AC8(void) {
    return 1;
}
/* localdecomp:end func_003B4AC8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B4AD0);

/* localdecomp:start func_003B4AD8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AD8(void) {
    return 0;
}
/* localdecomp:end func_003B4AD8 */

/* localdecomp:start func_003B4AE0 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AE0(void) {
    return 1;
}
/* localdecomp:end func_003B4AE0 */

/* localdecomp:start func_003B4AE8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AE8(void) {
    return 0;
}
/* localdecomp:end func_003B4AE8 */

/* localdecomp:start func_003B4AF0 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AF0(void) {
    return 0;
}
/* localdecomp:end func_003B4AF0 */

/* localdecomp:start func_003B4AF8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AF8(void) {
    return 0;
}
/* localdecomp:end func_003B4AF8 */

/* localdecomp:start func_003B4B00 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4B00(void) {
    return 1;
}
/* localdecomp:end func_003B4B00 */

/* localdecomp:start func_003B4B08 */
extern void exec_disc_program(s32, s32);
 
/* Calls `exec_disc_program`(0, 0), which hands the path at `exec_program_path` and an argument list to
   `shutdown_and_exec` (probably launching another program). */
void menu_action_exec_program(void) {
    exec_disc_program(0, 0);
}
/* localdecomp:end func_003B4B08 */

/* localdecomp:start func_003B4B28 */
extern void func_003BBB68(s32);
extern void card_set_buffer(void *);
extern void save_screen_set_mode(s32);
extern s32 save_screen_gui_get(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern void gui_screen_stop(void *p);
extern u8 save_screen_buffer[];
/* Menu action: opens the save slot screen in mode 2 with `save_screen_buffer` as the save buffer, and
   calls `gui_screen_stop` on the menu screen. */
void main_menu_new_game(void) {
    func_003BBB68(1);
    card_set_buffer(save_screen_buffer);
    save_screen_set_mode(2);
    gui_screen_queue_next(save_screen_gui_get());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B4B28 */

/* localdecomp:start func_003B4B78 */
extern void func_003BBB68(s32);
extern void save_screen_set_mode(s32);
extern s32 save_screen_gui_get(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern void gui_screen_stop(void *p);
/* Menu action: opens the save slot screen in mode 1 and calls `gui_screen_stop` on the menu screen. */
void main_menu_load_game(void) {
    save_screen_set_mode(1);
    func_003BBB68(1);
    gui_screen_queue_next(save_screen_gui_get());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B4B78 */

/* localdecomp:start func_003B4BC0 */
extern s32 options_screen(void);
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();   /* no prototype: `main_menu_screen_get_with_arg` passes an arg */
extern void gui_screen_stop(void *p);
 
/* Menu action: opens the screen returned by `options_screen` and calls `gui_screen_stop` on the menu
   screen. */
void main_menu_options(void) {
    gui_screen_queue_next(options_screen());
    gui_screen_stop(main_menu_screen());
}
/* localdecomp:end func_003B4BC0 */

/* localdecomp:start func_003B4BF8 */
extern u8 boot_movie_queue[];
extern s32 popup_queue_push();
extern s32 popup_queue_show_next(void *);
/* Queues item 0x2B on the `boot_movie_queue` queue (probably a movie) and starts it. */
void main_menu_movie_play(void) {
    popup_queue_push(boot_movie_queue, 0x2B);
    popup_queue_show_next(boot_movie_queue);
}
/* localdecomp:end func_003B4BF8 */
