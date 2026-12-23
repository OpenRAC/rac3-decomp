#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003B4768();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4768 */
typedef struct { u8 b[0x14]; } E_3AEDF8;
extern E_3AEDF8 D_00240AA0[];
extern s32 D_001DA130;
extern void **func_003B4A10(void **);
/* Returns unpack job `index` of four static ones, constructing them all on first use. */
s32 *func_003B4768(s32 index) {
    s32 i;
    E_3AEDF8 *job;
    if (D_001DA130 == 0) {
        job = D_00240AA0;
        i = 3;
        do {
            func_003B4A10((void **)job);
            i--;
            job++;
        } while (i != -1);
        D_001DA130 = 1;
    }
    return (s32 *)&D_00240AA0[index];
}
/* localdecomp:end func_003B4768 */
