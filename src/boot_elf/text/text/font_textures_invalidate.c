#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0038E518(void);
/* --- end of declarations from other files --- */

/* declarations of 38E488.c's earlier functions */
extern s32 D_001D5B34;
extern u8 *D_001D5B38;
extern u8 *D_001D5B3C;
extern s32 D_001D55E8;
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);

extern s32 D_001D9BC8[];

/* localdecomp:start func_0038E518 */
extern s32 D_001D9BC8[];
extern s32 D_001D5B34;
/* Marks the uploaded fonts as out of date, so the next func_0038E2B0 call uploads them again. */
void func_0038E518(void) { D_001D5B34 = D_001D9BC8[0] - 1; }
/* localdecomp:end func_0038E518 */
