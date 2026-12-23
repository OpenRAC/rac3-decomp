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

typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } S_38ED78;
extern S_38ED78 D_00331AE0[];
extern s32 func_00393348();
/* localdecomp:start func_003934B8 */
/* Finds the HUD widget with this handle and replaces its contents with nothing (animation
   0xFFFF, no callbacks). Returns 1 if the handle was found, else 0. */
s32 func_003934B8(s32 handle) {
    s32 i;
    S_38ED78 *widgets = D_00331AE0;
    for (i = 0; i < 13; i++) {
        if (widgets[i].id == handle) break;
    }
    if (i < 13) {
        func_00393348(i, 0xFFFF, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003934B8 */
