#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_activate_row.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


typedef struct ImageLoader ImageLoader;
struct ImageLoader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Menu1c4SlideToPreviousImageLoaderVtable *vt;
};


/* localdecomp:start func_L01_004A1910 */
extern struct Menu106Rows menu_106_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];

/* Recomputes which rows of the menu titled with text 0x106 are unlocked: by one flag bit (types
   0 and 2), by all the bits in a list (type 1) or by a byte flag (type 3); other rows are always
   unlocked. */
void menu_106_refresh_unlocks(void) {
    s32 i = 0;
    s32 next_row;
    while (menu_106_rows[i].state != 0) {
        switch (menu_106_rows[i].state2) {
        case 1: {
            s32 k;
            menu_106_rows[i].enabled = 1;
            next_row = i + 1;
            for (k = 0; ((u32 *)menu_106_rows[i].unk_0C)[k] != 0; k++) {
                menu_106_rows[i].enabled = menu_106_rows[i].enabled && (popup_seen_bits[((u32 *)menu_106_rows[i].unk_0C)[k] >> 2] & (1 << (((u32 *)menu_106_rows[i].unk_0C)[k] & 31))) != 0;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu106Rows *row = &menu_106_rows[i];
            next_row = i + 1;
            row->enabled = (popup_seen_bits[(u32)menu_106_rows[i].unk_0C >> 2] & (1 << (menu_106_rows[i].unk_0C & 31))) != 0;
            break;
        }
        case 3: {
            struct Menu106Rows *row = &menu_106_rows[i];
            next_row = i + 1;
            row->enabled = D_00142693[0] != 0;
            break;
        }
        case 4:
        default: {
            struct Menu106Rows *row = &menu_106_rows[i];
            next_row = i + 1;
            row->enabled = 1;
            break;
        }
        }
        i = next_row;
    }
}
/* localdecomp:end func_L01_004A1910 */

/* localdecomp:start func_L01_004A1AC8 */
extern s32 options_menu_get_screen(s32);
extern s32 menu_106_selected_row;
extern u8 popup_queue[];
extern s32 popup_queue_push(void *, s32);
extern s32 help_log_get_screen(void);
extern void options_menu_open_stub(s32);
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);
extern s32 camera_help_screen_get(void);

/* Activates the selected row of the menu titled with text 0x106, if it is unlocked: types 0 and
   1 queue one entry or a list of entries; type 4 rows open the help log (label 0x1CF), the
   options menu (0x112) or the screen from `camera_help_screen_get` (0x113). */
void menu_106_activate_row(s32 screen) {
    s32 k;
    if (!menu_106_rows[menu_106_selected_row].enabled) return;
    switch (menu_106_rows[menu_106_selected_row].state2) {
    case 0:
        popup_queue_push(popup_queue, menu_106_rows[menu_106_selected_row].unk_0C);
        break;
    case 1:
        k = 0;
        if (((s32 *)menu_106_rows[menu_106_selected_row].unk_0C)[0] != 0) {
            do {
                popup_queue_push(popup_queue, ((s32 *)menu_106_rows[menu_106_selected_row].unk_0C)[k]);
                k++;
            } while (((s32 *)menu_106_rows[menu_106_selected_row].unk_0C)[k] != 0);
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
    default:
        if (menu_106_rows[menu_106_selected_row].enabled) {
            switch (menu_106_rows[menu_106_selected_row].state) {
            case 0x1CF:
                gui_screen_set_next(help_log_get_screen());
                gui_screen_set_stopped(screen);
                break;
            case 0x112:
                options_menu_open_stub(1);
                gui_screen_set_next(options_menu_get_screen(0));
                gui_screen_set_stopped(screen);
                break;
            case 0x113:
                gui_screen_set_next(camera_help_screen_get());
                gui_screen_set_stopped(screen);
                break;
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_004A1AC8 */

/* localdecomp:start func_L01_004A1CA8 */
extern s32 buffer_pool_take(s32);
extern s32 image_loader_get(s32);
extern void image_loader_configure(s32, s32, s32, s32, void *);
extern s32 menu_106_image_buffer;
extern s32 menu_106_second_image_buffer;
extern u8 disc_toc[];

typedef struct {
    /* 0x0000 */ u8 pad_00[0x4954 + DISC_TOC_SHIFT];
    /* 0x4954 */ s32 unk_4954;
} Menu106ActivateRowDiscTable;


/* Takes two pooled buffers and gives them, with the level's disc table, to the image loader of
   this menu. */
void menu_106_images_load(void) {
    u8 *disc_table;
    s32 loader;

    menu_106_image_buffer = buffer_pool_take(0);
    menu_106_second_image_buffer = buffer_pool_take(0);
    loader = image_loader_get(0);
    disc_table = disc_toc;
    image_loader_configure(loader, menu_106_image_buffer, menu_106_second_image_buffer, ((Menu106ActivateRowDiscTable *)disc_table)->unk_4954, disc_table + 0x7070 + DISC_TOC_SHIFT);
}
/* localdecomp:end func_L01_004A1CA8 */

/* localdecomp:start func_L01_004A1D00 */
extern void *menu_106_image_buffer_004A1D00;
extern void *menu_106_second_image_buffer_004A1D00;
extern void *image_loader_get_004A1D00(s32);
extern void buffer_pool_release(s32);
/* Shuts down this menu's image loader and returns its two buffers to the pool. */
void menu_106_images_free(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get_004A1D00)(0);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&menu_106_image_buffer_004A1D00));
    buffer_pool_release((*(s32 *)&menu_106_second_image_buffer_004A1D00));
}
/* localdecomp:end func_L01_004A1D00 */
