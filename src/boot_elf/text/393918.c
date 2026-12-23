#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00393918();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393918 */
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
typedef struct { s32 x0; u8 pad[0x3C]; s16 x40; u8 x42; u8 x43; s32 x44; } S_38ED00;
extern E_38ED00 *D_001D9EA4[];
s32 func_00393348(s32);
/* Gives a widget the HUD animation named by key, falling back to the first entry if the key is
   not found. */
void func_00393918(S_38ED00 *widget, s32 key) {
    s32 index = func_00393348(key);
    if (index < 0) index = 0;
    widget->x0 = D_001D9EA4[0][index].x0;
    widget->x40 = index;
    widget->x42 = D_001D9EA4[0][index].x6;
    widget->x44 = D_001D9EA4[0][index].x4;

}
/* localdecomp:end func_00393918 */
