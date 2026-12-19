#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0029A6A0(s32 a0);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029A6A0 */
typedef struct { s32 id; s32 a; s32 b; } E_5BEF30;
extern E_5BEF30 D_0027AF80[];
s32 func_0029A6A0(s32 a0) {
    s32 i;
    for (i = 0; D_0027AF80[i].id != -1; i++) {
        if (D_0027AF80[i].id == a0) return 1;
    }
    return 0;
}
/* localdecomp:end func_0029A6A0 */
