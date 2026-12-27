#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/help_log_handle_back.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_004A2840 */
/* Does nothing. */
void func_L01_004A2840(void) {

}
/* localdecomp:end func_L01_004A2840 */

/* localdecomp:start func_L01_004A2848 */
extern void *image_loader_get(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void **unk_04;
} HelpLogHandleBackLoader;

/* Shuts down image loader 1. */
void image_loader_1_shutdown(void) {
    HelpLogHandleBackLoader *loader = image_loader_get(1);
    ((void (*)(void *))(loader->unk_04)[3])(loader);
}
/* localdecomp:end func_L01_004A2848 */

/* localdecomp:start func_L01_004A2878 */
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 menu_106_get_screen(void);
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* On triangle, select or start, leaves the help log for the menu titled with text 0x106. */
void help_log_handle_back(s32 screen) {
    if (hero_pad->menu_pressed & 0x910) {
        gui_screen_set_next(menu_106_get_screen());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_004A2878 */
