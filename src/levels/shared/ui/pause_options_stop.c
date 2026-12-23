#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_stop.h"

typedef struct {
    s32 pad[3];
    s32 val;
} MusicVolumeSettings;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6EC0 - 0x4958];
    u8 fX[1];
} PauseImageToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} E_002EB338;
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} PauseMenuRow;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} MenuPadButtons;

/* localdecomp:start func_L01_00491A30 */
extern s32 pause_options_selected_row[2];
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void gui_slot_release(s32);
extern void pause_options_image_loader_stop(void);
extern void disc_read_update(s32);
extern void popup_reset(void);

/* Stop callback of the pause options menu: remembers the selected row for this context, releases
   GUI slots and the image loader, waits for disc work and resets the popup. */
void pause_options_stop(void) {
    s32 context;

    context = gui_context_index();
    pause_options_selected_row[context] = list_widget_selected_row(list_widget_get(gui_context_index()));
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    pause_options_image_loader_stop();
    disc_read_update(1);
    popup_reset();
}
/* localdecomp:end func_L01_00491A30 */

/* localdecomp:start func_L01_00491AB0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the pause options menu; only calls the shared pause-menu one, which is
   empty. */
void pause_options_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00491AB0 */

/* localdecomp:start func_L01_00491AD0 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the pause options menu; only calls the shared pause-menu one. */
void pause_options_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00491AD0 */
