#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/unlock_menu_update.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

/* declared by functions of L01_00499C80.c, which this file was cut from */
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } UnlockMenuPadView;
extern UnlockMenuPadView *hero_pad[] __attribute__((section(".sdata")));
extern u8 D_L01_001D672C[] __attribute__((section(".sdata")));
extern s32 func_L01_00498610(s32);
extern void func_L01_004990A8(s32 a, s32 b);
extern u8 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(int);
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern void disc_read_update(s32 a0);
extern void unlock_menu_update();

/* localdecomp:start func_L01_0049B7D0 */
extern s32 unlock_menu_has_locked_row;
extern void unlock_menu_follow_selection(void);
extern void unlock_menu_handle_input(void *a0);
extern void gui_screen_set_stopped(void *);

/* Per-frame update of the unlockable-entries menu: updates the list (without up and down while
   any entry is locked), the details and the buttons, and leaves when a close has been requested. */
void unlock_menu_update(void *screen) {
    s32 pressed = hero_pad[0]->w1C4;

    if (unlock_menu_has_locked_row != 0) {
        pressed &= ~0x5000;
    }
    func_L01_004990A8(func_L01_00498610(0), pressed);
    unlock_menu_follow_selection();
    unlock_menu_handle_input(screen);
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_0049B7D0 */

/* localdecomp:start func_L01_0049B878 */
extern void gui_slot_release(s32);
extern void unlock_menu_image_loader_stop(void);
extern void disc_read_update(s32);

/* Stop callback of the unlockable-entries menu: releases GUI slots 16, 17 and 20 and the image
   loader buffers and waits for the disc. */
void unlock_menu_exit(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    unlock_menu_image_loader_stop();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049B878 */

/* localdecomp:start func_L01_0049B8B8 */
extern void pause_menu_screen_draw_empty();
 
/* Pre-draw callback of the unlockable-entries menu; the routine it calls is empty. */
void unlock_menu_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049B8B8 */

/* localdecomp:start func_L01_0049B8D8 */
extern void pause_menu_screen_post_draw();
 
/* Post-draw callback of the unlockable-entries menu: runs the pause menu's shared post-draw. */
void unlock_menu_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0049B8D8 */
