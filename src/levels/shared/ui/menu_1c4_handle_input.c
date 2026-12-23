#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c4_handle_input.h"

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

/* localdecomp:start func_L01_0049E228 */
extern s32 menu_1c4_locked_rows_browsable;
extern s32 menu_1c4_selected_row;
__asm__(".extern D_L01_001D94C4, 4");
__asm__(".extern D_L01_001D94C8, 4");
extern UnlockMenuRow menu_1c4_rows[];
extern u8 *hero_pad;
extern void menu_1c4_activate_row(void *);
extern void *unlock_menu_screen_get(void);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped(void *);

/* Input handling of the menu titled with text 0x1C4: left or L1 and right or R1 step to the
   previous or next row, skipping locked rows unless `menu_1c4_locked_rows_browsable` is set; cross activates the
   row; triangle, select or start goes back. */
void menu_1c4_handle_input(void *screen) {
    s32 searching = 1;
    s32 previous_row = menu_1c4_selected_row;

    if (previous_row >= 0) {
        if (*(unsigned long *)(hero_pad + 0x1C0) & 0x800400000000UL) {
            do {
                menu_1c4_selected_row--;
                if (menu_1c4_selected_row < 0) {
                    menu_1c4_selected_row = previous_row;
                    searching = 0;
                } else if (menu_1c4_rows[menu_1c4_selected_row].x14 != 0 || menu_1c4_locked_rows_browsable != 0) {
                    searching = 0;
                }
            } while (searching);
        } else if (*(unsigned long *)(hero_pad + 0x1C0) & 0x200800000000UL) {
            do {
                menu_1c4_selected_row++;
                if (menu_1c4_rows[menu_1c4_selected_row].x0 == 0) {
                    menu_1c4_selected_row = previous_row;
                    searching = 0;
                } else if (menu_1c4_rows[menu_1c4_selected_row].x14 != 0 || menu_1c4_locked_rows_browsable != 0) {
                    searching = 0;
                }
            } while (searching);
        } else if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            menu_1c4_activate_row(screen);
        }
    }
    if (*(s32 *)(hero_pad + 0x1C4) & 0x910) {
        gui_screen_set_next(unlock_menu_screen_get());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_0049E228 */
