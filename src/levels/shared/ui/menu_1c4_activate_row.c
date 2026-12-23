#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c4_activate_row.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Menu1c4RowText;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} Menu1c4RowView;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} Menu1c4RowPictureView;

/* localdecomp:start func_L01_0049E000 */
extern s32 menu_1c4_selected_row;
extern UnlockMenuRow menu_1c4_rows[];
extern u8 popup_queue[];
extern s32 popup_queue_push(void *, s32);
extern void popup_queue_show_next(void *);
extern s32 menu_1c3_screen_get(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(void *);

/* Activates the selected row of the menu titled with text 0x1C4, if it is unlocked: queues and
   starts its one entry (type 0) or list of entries (type 1); the row with label 0x1C2 opens the
   menu titled with text 0x1C3 instead. */
void menu_1c4_activate_row(void *screen) {
    s32 i;

    if (!menu_1c4_rows[menu_1c4_selected_row].x14) {
        return;
    }
    switch (menu_1c4_rows[menu_1c4_selected_row].x10) {
    case 0:
        popup_queue_push(popup_queue, menu_1c4_rows[menu_1c4_selected_row].xC);
        popup_queue_show_next(popup_queue);
        return;
    case 1:
        for (i = 0; ((s32 *)menu_1c4_rows[menu_1c4_selected_row].xC)[i] != 0; i++) {
            popup_queue_push(popup_queue, ((s32 *)menu_1c4_rows[menu_1c4_selected_row].xC)[i]);
        }
        popup_queue_show_next(popup_queue);
        return;
    case 2:
    case 3:
        return;
    case 4:
    default:
        if (!menu_1c4_rows[menu_1c4_selected_row].x14) {
            return;
        }
        if (menu_1c4_rows[menu_1c4_selected_row].x0 == 0x1C2) {
            gui_screen_set_next(menu_1c3_screen_get());
            gui_screen_set_stopped(screen);
        }
        return;
    }
}
/* localdecomp:end func_L01_0049E000 */

/* localdecomp:start func_L01_0049E190 */
extern MenuDiscTableView disc_toc[];
extern void *menu_1c4_image_buffer_a;
extern void *menu_1c4_image_buffer_b;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and gives them, with the level's disc table, to image loader 0. */
void menu_1c4_image_loader_start(void) {
    menu_1c4_image_buffer_a = buffer_pool_take(1);
    menu_1c4_image_buffer_b = buffer_pool_take(1);
    image_loader_configure(image_loader_get(0), (s32)menu_1c4_image_buffer_a, (s32)menu_1c4_image_buffer_b, disc_toc->f4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_0049E190 */

/* localdecomp:start func_L01_0049E1E8 */
extern void *image_loader_get(s32);
extern void *menu_1c4_image_buffer_a;
extern void *menu_1c4_image_buffer_b;
extern void buffer_pool_release(s32);
/* Shuts down image loader 0 and returns its two buffers to the pool. */
void menu_1c4_image_loader_stop(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&menu_1c4_image_buffer_a));
    buffer_pool_release((*(s32 *)&menu_1c4_image_buffer_b));
}
/* localdecomp:end func_L01_0049E1E8 */
