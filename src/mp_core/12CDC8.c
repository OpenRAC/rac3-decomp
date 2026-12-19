#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012CDC8 */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } S_124988;
extern s32 D_0019E420[];
extern s32 D_0019E424[];
extern u8 D_001B4650[];
extern u8 D_001B4660[];
extern s32 func_00126260(void *);
void func_0012CDC8(void) {
    S_124988 s;
    s.f4 = 1;
    s.f8 = 1;
    s.f14 = D_001B4650;
    s.f24 = 1;
    s.f28 = 1;
    s.f34 = D_001B4660;
    D_0019E420[0] = func_00126260(&s);
    D_0019E424[0] = func_00126260((u8 *)&s + 0x20);
}
/* localdecomp:end func_0012CDC8 */
