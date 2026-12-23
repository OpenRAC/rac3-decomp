#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_00396968(s32, s32);
extern s32 func_00396968();
/* --- end of declarations from other files --- */

/* declarations of 396690.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_00396838(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
extern E_38ED00 *D_001D9EA4[];
s32 func_00392F68(s32);

typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } S_391FD8;
extern S_391FD8 D_00331AE0_00396838[];
extern s32 D_001D9EC0;
extern s32 D_001D9BDC;
extern s32 D_001D9E94;
extern s32 D_001D9DF8;
extern s32 D_001D9DFC;
extern s32 D_001D9E00;
extern s32 D_001D5B94;

/* localdecomp:start func_00396968 */
typedef struct { s16 a; s16 b; } P_392108;
typedef struct { s32 w; s32 pad; } W_392108;
extern u8 D_001D5EA5;
extern P_392108 *D_001D9EA8[];
extern W_392108 *D_001D9EAC[];
extern W_392108 *D_001D9EB0[];
/* Looks up icon_id in the HUD animation table and returns the texture index of its frame, or 0
   if there is no such frame or either of its images is not loaded (top bit set). Once a lookup
   returns -1, D_001D5EA5 latches and every later call returns 0. */
s32 func_00396968(s32 icon_id, s32 frame) {
    s32 entry_index;
    s32 texture;
    u32 mask;
    E_38ED00 *entry;
    P_392108 *pair;
    if (D_001D5EA5 == 0) {
        entry_index = func_00392F68(icon_id);
        D_001D5EA5 = (u32)entry_index >> 31;
        entry = (E_38ED00 *)((entry_index << 3) + (s32)D_001D9EA4[0]);
        if (entry->x0 != 0xFFFF && frame < entry->x2) {
            texture = entry->x4 + frame;
            pair = (P_392108 *)((texture << 2) + (s32)D_001D9EA8[0]);
            if ((D_001D9EB0[0][pair->a].w & 0x80000000) == 0) {
                return (D_001D9EAC[0][pair->b].w & 0x80000000) ? 0 : texture;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00396968 */
