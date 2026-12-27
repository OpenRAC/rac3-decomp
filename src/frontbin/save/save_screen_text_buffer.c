#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_text_buffer.h"
#include "structs/globals_system.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_request_set_7(void);
extern void save_screen_request_level(s32);
extern void save_screen_text_buffers_init(void);
extern s32 save_screen_text_buffer(u32);
extern s32 level_picture_id(s32);
extern s32 save_screen_request_is(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BB0D8 */
extern s32 save_screen_request[];
 
/* Sets the request word `save_screen_request` to 7. */
void save_screen_request_set_7(void) {
    save_screen_request[0] = 7;
}
/* localdecomp:end func_003BB0D8 */

/* localdecomp:start func_003BB0E8 */

extern struct SaveScreenBlock save_screen_block;

/* Sets the request word `save_screen_request` to 1 and stores the level (callers pass the current one)
   after it. */
void save_screen_request_level(s32 level) {
    save_screen_block.unk_74 = 1;
    save_screen_block.level = level;
}
/* localdecomp:end func_003BB0E8 */

/* localdecomp:start func_003BB100 */
/* Returns whether the request word `save_screen_request` equals request. */
s32 save_screen_request_is(s32 request) {
    return save_screen_request[0] == request;
}
/* localdecomp:end func_003BB100 */

/* localdecomp:start func_003BB118 */
/* Returns the address of save screen text buffer index (0 to 3), or 0 for any other index. */
s32 save_screen_text_buffer(u32 index) {
    if (index < 4) {
        return ((struct { s32 pad[3]; s32 arr[4]; } *)&save_screen_block)->arr[index];
    }
    return 0;
}
/* localdecomp:end func_003BB118 */

LINKER_REMNANT("asm/remnants", func_003BB140);

/* localdecomp:start func_003BB148 */
extern s8 level_save_picture_ids[1];
/* Returns the picture id of the level from `level_save_picture_ids`, or -1 for levels of 60 or more. */
s32 level_picture_id(s32 level) {
    if (level >= 60) return -1;
    return level_save_picture_ids[level];
}
/* localdecomp:end func_003BB148 */

LINKER_REMNANT("asm/remnants", func_003BB170);

/* localdecomp:start func_003BB180 */
extern struct SaveScreenBlock save_screen_block_003BB180[];
extern u8 save_screen_text_storage[];
extern void fill_words();
/* Clears the save screen's four 0x800-byte text buffers and records their addresses. */
void save_screen_text_buffers_init(void) {
    s32 i;
    u8 *storage = save_screen_text_storage;
    for (i = 0; i < 4; i++) { u8 *buffer = storage + i * 0x800; save_screen_block_003BB180[0].unk_0C[i] = buffer; fill_words(buffer, 0, 0x800); }
}
/* localdecomp:end func_003BB180 */
