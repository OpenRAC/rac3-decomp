#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_handle_input.h"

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

/* declared by functions of L01_004A1910.c, which this file was cut from */
extern s32 menu_106_selected_row;
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* localdecomp:start func_L01_004A1D40 */
extern u8 *hero_pad;
__asm__(".extern D_L01_001D9660, 4");
extern s32 pause_menu_main_screen(void);
extern void level_sound_play(s32, s32, s32);
extern s32 pause_options_menu_get(s32);
extern s32 pause_list_menu_get(void);

/* Input handling of the menu titled with text 0x106: cross activates the row; triangle, select
   or start goes to the pause menu's main screen; L2 and R2 switch to other menu screens. */
void menu_106_handle_input(s32 screen) {
    u32 pressed;

    if (menu_106_selected_row >= 0 && (*(s32 *)(hero_pad + 0x1C4) & 0x40)) {
        menu_106_activate_row(screen);
    }
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 0x910) {
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(screen);
    } else if (pressed & 1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(0));
        gui_screen_set_stopped(screen);
    } else if (pressed & 2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_list_menu_get());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_004A1D40 */
