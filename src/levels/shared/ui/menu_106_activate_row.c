#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_activate_row.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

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
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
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
} S_2EC760_0049E648;

/* localdecomp:start func_L01_004A1910 */
extern UnlockMenuRow menu_106_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];

/* Recomputes which rows of the menu titled with text 0x106 are unlocked: by one flag bit (types
   0 and 2), by all the bits in a list (type 1) or by a byte flag (type 3); other rows are always
   unlocked. */
void menu_106_refresh_unlocks(void) {
    s32 i = 0;
    s32 next_row;
    while (menu_106_rows[i].x0 != 0) {
        switch (menu_106_rows[i].x10) {
        case 1: {
            s32 k;
            menu_106_rows[i].x14 = 1;
            next_row = i + 1;
            for (k = 0; ((u32 *)menu_106_rows[i].xC)[k] != 0; k++) {
                menu_106_rows[i].x14 = menu_106_rows[i].x14 && (popup_seen_bits[((u32 *)menu_106_rows[i].xC)[k] >> 2] & (1 << (((u32 *)menu_106_rows[i].xC)[k] & 31))) != 0;
            }
            break;
        }
        case 0:
        case 2: {
            UnlockMenuRow *row = &menu_106_rows[i];
            next_row = i + 1;
            row->x14 = (popup_seen_bits[(u32)menu_106_rows[i].xC >> 2] & (1 << ((u32)menu_106_rows[i].xC & 31))) != 0;
            break;
        }
        case 3: {
            UnlockMenuRow *row = &menu_106_rows[i];
            next_row = i + 1;
            row->x14 = D_00142693[0] != 0;
            break;
        }
        case 4:
        default: {
            UnlockMenuRow *row = &menu_106_rows[i];
            next_row = i + 1;
            row->x14 = 1;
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
extern UnlockMenuRow menu_106_rows[];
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
    if (!menu_106_rows[menu_106_selected_row].x14) return;
    switch (menu_106_rows[menu_106_selected_row].x10) {
    case 0:
        popup_queue_push(popup_queue, menu_106_rows[menu_106_selected_row].xC);
        break;
    case 1:
        k = 0;
        if (((s32 *)menu_106_rows[menu_106_selected_row].xC)[0] != 0) {
            do {
                popup_queue_push(popup_queue, ((s32 *)menu_106_rows[menu_106_selected_row].xC)[k]);
                k++;
            } while (((s32 *)menu_106_rows[menu_106_selected_row].xC)[k] != 0);
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
    default:
        if (menu_106_rows[menu_106_selected_row].x14) {
            switch (menu_106_rows[menu_106_selected_row].x0) {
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
extern s32 func_L01_0047EF58(s32);
extern s32 func_L01_00494160(s32);
extern void func_L01_00494390(s32, s32, s32, s32, void *);
extern s32 menu_106_image_buffer;
extern s32 menu_106_second_image_buffer;
extern u8 disc_toc[];

/* Takes two pooled buffers and gives them, with the level's disc table, to the image loader of
   this menu. */
void menu_106_images_load(void) {
    u8 *disc_table;
    s32 loader;

    menu_106_image_buffer = func_L01_0047EF58(0);
    menu_106_second_image_buffer = func_L01_0047EF58(0);
    loader = func_L01_00494160(0);
    disc_table = disc_toc;
    func_L01_00494390(loader, menu_106_image_buffer, menu_106_second_image_buffer, *(s32 *)(disc_table + 0x4954), disc_table + 0x7070);
}
/* localdecomp:end func_L01_004A1CA8 */

/* localdecomp:start func_L01_004A1D00 */
extern void *menu_106_image_buffer_004A1D00;
extern void *menu_106_second_image_buffer_004A1D00;
extern void *func_L01_00494160_004A1D00(s32);
extern void func_L01_0047F018(s32);
/* Shuts down this menu's image loader and returns its two buffers to the pool. */
void menu_106_images_free(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))func_L01_00494160_004A1D00)(0);
    loader->vt->fn(loader);
    func_L01_0047F018((*(s32 *)&menu_106_image_buffer_004A1D00));
    func_L01_0047F018((*(s32 *)&menu_106_second_image_buffer_004A1D00));
}
/* localdecomp:end func_L01_004A1D00 */
