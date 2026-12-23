#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/help_log_handle_back.h"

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

/* localdecomp:start func_L01_004A2840 */
/* Does nothing. */
void func_L01_004A2840(void) {

}
/* localdecomp:end func_L01_004A2840 */

/* localdecomp:start func_L01_004A2848 */
extern void *image_loader_get(s32);
/* Shuts down image loader 1. */
void image_loader_1_shutdown(void) {
    void *loader = image_loader_get(1);
    ((void (*)(void *))(*(void ***)((u8 *)loader + 0x4))[3])(loader);
}
/* localdecomp:end func_L01_004A2848 */

/* localdecomp:start func_L01_004A2878 */
extern char *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 menu_106_get_screen(void);
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* On triangle, select or start, leaves the help log for the menu titled with text 0x106. */
void help_log_handle_back(s32 screen) {
    if (*(s32 *)(hero_pad + 0x1C4) & 0x910) {
        gui_screen_set_next(menu_106_get_screen());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_004A2878 */
