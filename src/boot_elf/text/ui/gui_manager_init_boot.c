#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_manager_init_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *gui_manager_init();
/* --- end of declarations from other files --- */

void fill_words(void *, s32, s32);
typedef struct { u8 pad0[0x4]; u8 *f4; } S_001DA9B8_003E16B8;
extern S_001DA9B8_003E16B8 gui_manager[];
extern u8 gui_manager_static_data[];
/* localdecomp:start func_003E6FC0 */
/* Initializes the GUI manager: points it at its static data block, clears the context table,
   heap slots, object table and both callback lists, and returns the manager. */
void *gui_manager_init() {
    gui_manager->f4 = gui_manager_static_data;
    fill_words(gui_manager_static_data + 0x18, 0, 8);
    fill_words(gui_manager->f4, 0, 0x14);
    fill_words(gui_manager->f4 + 0x20, 0, 0x30);
    fill_words(gui_manager->f4 + 0x50, 0, 0x10);
    fill_words(gui_manager->f4 + 0x64, 0, 0x10);
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x60)) = 0;
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x74)) = 0;
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x14)) = 0;
    return gui_manager;
}
/* localdecomp:end func_003E6FC0 */
