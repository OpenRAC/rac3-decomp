#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_help_screen_update.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} CameraHelpDiscToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} CameraHelpEntry;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern void camera_help_screen_stop();
extern void camera_help_screen_update();

/* localdecomp:start func_L01_00499F00 */
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } UnlockMenuPadView;
extern UnlockMenuPadView *hero_pad[] __attribute__((section(".sdata")));
extern u8 D_L01_001D672C[] __attribute__((section(".sdata")));
extern void camera_help_handle_input(void *a);
extern s32 func_L01_00498610(s32);
extern void func_L01_004990A8(s32 a, s32 b);
extern void camera_help_follow_selection(void);
extern u8 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern void gui_screen_set_stopped(void *);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(int);

/* Per-frame update of the camera-dependent help list: handles closing, updates the list and the
   selected entry's details, and leaves when a close has been requested. */
void camera_help_screen_update(void *screen) {
    camera_help_handle_input(screen);
    func_L01_004990A8(func_L01_00498610(0), hero_pad[0]->w1C4);
    camera_help_follow_selection();
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00499F00 */

/* localdecomp:start func_L01_00499F88 */
extern s32 camera_help_shown_row;
extern void gui_slot_release(s32);
extern void camera_help_image_loader_stop(void);
extern void disc_read_update(s32);
/* Stop callback of the camera-dependent help list: forgets the shown row, releases GUI slots 16,
   17 and 20 and the loader buffers and waits for the disc. */
void camera_help_screen_stop(void) {
    camera_help_shown_row = -1;
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    camera_help_image_loader_stop();
    disc_read_update(1);
}
/* localdecomp:end func_L01_00499F88 */

/* localdecomp:start func_L01_00499FD0 */
extern void pause_menu_screen_draw_empty();
 
/* Pre-draw callback of the camera-dependent help list; the routine it calls is empty. */
void camera_help_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00499FD0 */

/* localdecomp:start func_L01_00499FF0 */
extern void pause_menu_screen_post_draw();
 
/* Post-draw callback of the camera-dependent help list: runs the pause menu's shared post-draw. */
void camera_help_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00499FF0 */
