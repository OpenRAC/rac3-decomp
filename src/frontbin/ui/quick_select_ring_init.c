#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00393538();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } S_38ED78;
extern S_38ED78 D_00331AE0[];
extern s32 func_00392F68(s32 key);

/* US draft of func_00393BE8 (rac3-uya-decomp func_0038F3A0, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_00393BE8 */
typedef struct { u8 pad[0x48]; s16 h48; s16 h4A; u8 p2[0x58-0x4C]; s32 w58; s32 w5C; u8 p3[0x70-0x60]; s32 w70; s32 w74; s32 w78; } S_38F3A0;
extern void func_00393B58(s32);
/* Initializes the quick-select ring widget: loads the first ring, sets its size, clears its
   opening state, marks nothing selected (-2) and sets its timer to 25. */
void func_00393BE8(S_38F3A0 *widget) {
    func_00393B58(0);
    widget->w58 = 0xD2; widget->w5C = 0xC8; widget->w74 = -2; widget->w78 = 25; widget->h48 = 0; widget->h4A = 0; widget->w70 = 0;
}
/* localdecomp:end func_00393BE8 */
