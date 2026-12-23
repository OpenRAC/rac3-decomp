#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c4_update.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F78 - 0x4958];
    u8 f6F78[1];
} Menu1c3DiscToc;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct { s32 w0; s32 w4; s32 w8; u8 padC[0x18 - 0xC]; } Menu1c3Row;

/* localdecomp:start func_L01_0049D9E8 */
extern s32 menu_1c4_slide_state;
extern s32 menu_1c4_current_picture_id;
extern s32 menu_1c4_previous_picture_id;
extern s32 menu_1c4_next_picture_id;
extern void menu_1c4_handle_input(void);
extern void menu_1c4_show_selected_row(void);
extern s32 menu_1c4_slide_to_next(void);
extern s32 menu_1c4_slide_to_previous(void);
extern void menu_1c4_place_pictures(void);

/* Update callback of the menu titled with text 0x1C4. While idle it handles input and refreshes
   the selected row; while a picture slide runs it advances it and, when it ends, rotates the
   current, previous and next picture element ids. */
void menu_1c4_update(void) {
    s32 swap_id;

    switch (menu_1c4_slide_state) {
    case 0:
        menu_1c4_handle_input();
        menu_1c4_show_selected_row();
        break;
    case 1:
        if (menu_1c4_slide_to_next() == 0) {
            swap_id = menu_1c4_previous_picture_id;
            menu_1c4_previous_picture_id = menu_1c4_current_picture_id;
            menu_1c4_current_picture_id = menu_1c4_next_picture_id;
            menu_1c4_next_picture_id = swap_id;
            menu_1c4_slide_state = 0;
            menu_1c4_place_pictures();
        }
        break;
    case 2:
        if (menu_1c4_slide_to_previous() == 0) {
            swap_id = menu_1c4_next_picture_id;
            menu_1c4_next_picture_id = menu_1c4_current_picture_id;
            menu_1c4_current_picture_id = menu_1c4_previous_picture_id;
            menu_1c4_previous_picture_id = swap_id;
            menu_1c4_slide_state = 0;
            menu_1c4_place_pictures();
        }
        break;
    }
}
/* localdecomp:end func_L01_0049D9E8 */

/* localdecomp:start func_L01_0049DAB8 */
extern void gui_slot_release(int);
extern void menu_1c4_image_loader_stop(void);
extern void disc_read_update(int);

/* Exit callback of the menu titled with text 0x1C4: frees its GUI slots and image loader, then
   waits for any pending disc read. */
void menu_1c4_stop(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    menu_1c4_image_loader_stop();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049DAB8 */

/* localdecomp:start func_L01_0049DAF0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_draw_empty`,
   which is empty. */
void menu_1c4_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049DAF0 */

/* localdecomp:start func_L01_0049DB10 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_post_draw`. */
void menu_1c4_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0049DB10 */
