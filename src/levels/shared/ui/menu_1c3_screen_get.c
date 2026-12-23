#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_screen_get.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern s32 menu_1c3_screen_get(void);

/* localdecomp:start func_L01_0049C630 */
extern s32 menu_1c3_screen_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 menu_1c3_screen_ready;
extern s32 menu_1c3_screen[2];
extern void menu_1c3_start();
extern void menu_1c3_stop();
extern void menu_1c3_update();
extern void menu_1c3_pre_draw(void);
extern void menu_1c3_post_draw();
/* Returns the screen record of the menu titled with text 0x1C3, constructing it with its enter,
   exit, update, pre-draw and post-draw callbacks on first use. */
s32 menu_1c3_screen_get(void) {
    if (menu_1c3_screen_ready == 0) {
        gui_screen_init(menu_1c3_screen, (s32)menu_1c3_start, (s32)menu_1c3_stop, (s32)menu_1c3_update, (s32)menu_1c3_pre_draw, (s32)menu_1c3_post_draw);
        menu_1c3_screen_ready = 1;
    }
    return (s32)menu_1c3_screen;
}
/* localdecomp:end func_L01_0049C630 */
