#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_build_frame.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003B7640 */
#ifdef VERSION_ASIA
__asm__(".extern D_001D8A18_003B7640, 4");
extern s32 save_screen_mode;
extern s32 text_get_003B7288();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
void save_screen_build_frame(void) {
    s32 title_text_id = 0;
    s32 left_text_id = 0;
    s32 right_text_id = 0;
        switch (save_screen_mode) {
    case 0: title_text_id = 0x143; right_text_id = 0x100; break;
    case 1: title_text_id = 0x144; right_text_id = 0x100; break;
    case 2: title_text_id = 0x14E; right_text_id = 0x100; break;
    case 3: title_text_id = 0x1750; right_text_id = 0x100; break;
    }
    left_text_id = 0x1FDF;
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 8.7f, 0xD0008, text_get_003B7288(title_text_id), 0xD0006, left_text_id, 0xD0007, right_text_id);
}
#else
__asm__(".extern D_001D8A18_003B7640, 4");
extern s32 save_screen_mode;
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
/* Builds the save screen's frame with the title for its mode and two footer texts. */
void save_screen_build_frame(void) {
    s32 title_text_id = 0;
    s32 left_text_id = 0;
    s32 right_text_id = 0;
    switch (save_screen_mode) {
    case 0:
        title_text_id = 0x143;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 1:
        title_text_id = 0x144;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 2:
        title_text_id = 0x14E;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 3:
        title_text_id = 0x1750;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    }
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 8.7f, 0xD0008, text_get(title_text_id), 0xD0006, left_text_id, 0xD0007, right_text_id);
}
#endif
/* localdecomp:end func_003B7640 */
