#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_text_buffer.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void func_003BB490(void);
extern void save_screen_request_level(s32);
extern void save_screen_text_buffers_init(void);
extern s32 save_screen_text_buffer(u32);
extern s32 level_picture_id(s32);
extern s32 save_screen_request_is(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BB490 */
extern s32 screen_request_code[];
 
/* Sets the request word at `save_screen_request_block`+0x74 to 7. */
void func_003BB490(void) {
    screen_request_code[0] = 7;
}
/* localdecomp:end func_003BB490 */

/* localdecomp:start func_003BB4A0 */
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} ScreenRequestState;

extern ScreenRequestState save_screen_request_block;

/* Sets the request word at `save_screen_request_block`+0x74 to 1 with the argument, a level number at its caller,
   at +0x78. */
void save_screen_request_level(s32 level) {
    save_screen_request_block.field_74 = 1;
    save_screen_request_block.field_78 = level;
}
/* localdecomp:end func_003BB4A0 */

/* localdecomp:start func_003BB4B8 */
extern s32 screen_request_code[];
/* Returns whether the request word at `save_screen_request_block`+0x74 equals the argument. */
s32 save_screen_request_is(s32 request) {
    return screen_request_code[0] == request;
}
/* localdecomp:end func_003BB4B8 */

/* localdecomp:start func_003BB4D0 */
/* Returns the text buffer for column i (0 to 3) of the save slot list, or 0 if i is out of
   range. */
s32 save_screen_text_buffer(u32 column) {
    if (column < 4) {
        return ((struct { s32 pad[3]; s32 arr[4]; } *)&save_screen_request_block)->arr[column];
    }
    return 0;
}
/* localdecomp:end func_003BB4D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BB4F8);

/* localdecomp:start func_003BB500 */
extern s8 level_save_picture_ids[1];
/* Returns entry i of the signed byte table at `level_save_picture_ids` (the save screen uses it as a per-level
   image id), or -1 if i is 60 or more. */
s32 level_picture_id(s32 level) {
    if (level >= 60) return -1;
    return level_save_picture_ids[level];
}
/* localdecomp:end func_003BB500 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BB528);

/* US draft of `save_screen_text_buffers_init` (rac3-uya-decomp func_003BB460, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BB538 */
typedef struct { u8 pad[0xC]; u8 *buf[4]; } SaveListTextBuffers;
extern SaveListTextBuffers save_screen_request_block_003BB538[];
extern u8 save_list_text_memory[];
extern void fill_words();
/* Points the four text column buffers at consecutive 0x800 byte blocks from `save_list_text_memory` and clears
   them. */
void save_screen_text_buffers_init(void) {
    s32 i;
    u8 *base = save_list_text_memory;
    for (i = 0; i < 4; i++) { u8 *buffer = base + i * 0x800; save_screen_request_block_003BB538[0].buf[i] = buffer; fill_words(buffer, 0, 0x800); }
}
/* localdecomp:end func_003BB538 */
