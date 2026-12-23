#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B69F8 */
extern void func_00392F60(s32);
extern void func_0039E5E0(s32);
extern void func_003BB1F0(s32);
extern s32 func_003BB3A8(s32);
extern s32 D_001D8AA0;
extern s32 D_001D8A9C;
extern s32 D_001D8AAC;
extern s32 D_001D8AB0;
extern s32 D_001D8AA4;
extern s32 D_001D8AA8;
extern u8 D_001D5BDC[];
extern u8 D_001D5BDC_003B69F8[];
/* Takes the save screen's work buffers from the buffer pool and aligns each to 16 bytes. The
   save and backup buffers are only set up when D_001D5BDC is clear (probably: the screen was not
   opened from the pause menu). */
void func_003B69F8(void) {
    s32 save_block;
    s32 extra_block;
    s32 backup_block;
    s32 extra_buffer;
    s32 backup_buffer;

    if (D_001D5BDC[0] != 0) {
        func_003BB1F0(0);
    }
    save_block = func_003BB3A8(1);
    D_001D8AA0 = save_block;
    D_001D8A9C = (s32) ((save_block + 0xF) & 0xFFFFFFF0);
    if (D_001D5BDC_003B69F8[0] == 0) {
        extra_block = func_003BB3A8(1);
        D_001D8AAC = extra_block;
        extra_buffer = (extra_block + 0xF) & 0xFFFFFFF0;
        D_001D8AB0 = extra_buffer;
        func_00392F60(extra_buffer);
        backup_block = func_003BB3A8(1);
        D_001D8AA4 = backup_block;
        backup_buffer = (backup_block + 0xF) & 0xFFFFFFF0;
        D_001D8AA8 = backup_buffer;
        func_0039E5E0(backup_buffer);
    }
}
/* localdecomp:end func_003B69F8 */

/* localdecomp:start func_003B6A98 */
extern s32 func_003A5348(s32, s32, s32);
 
/* Slot action for an empty slot in load mode: plays menu sound 5. */
void func_003B6A98(void) {
    func_003A5348(5, 0, 0);
}
/* localdecomp:end func_003B6A98 */
