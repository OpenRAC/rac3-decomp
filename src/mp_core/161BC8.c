#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161BC8(void);
/* --- end of declarations from other files --- */

extern s32 D_001A2A64;
extern s32 D_001D3C40[];
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00148AB0(void *, s32 *, void *, s32);
extern s32 func_00148B40(void *, void *, s32, s32, void *, u32);
extern s32 func_001532B0(DmeTime *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_00153358(u32);

/* localdecomp:start func_00161BC8 */
/* Lists the interfaces and waits, two ticks at a time, for one whose flags have both low bits set:
   it becomes D_001A2A64. Returns 0, or 1 when the list fails, a query fails or 0x17318 passes. */
s32 func_00161BC8(void) {
    DmeTime timer;
    s32 flags;
    u32 elapsed;
    s32 count;
    s32 i;
    s32 found;
    s32 id;
    s32 ret;

    found = 0;
    elapsed = 0;
    count = func_00148AB0(D_001D3CC0, (s32 *)D_001D3D00, D_001D3C40, 0x20);
    ret = 1;
    if (count > 0) {
        func_001532B0(&timer);
    retry:
        for (i = 0; i < count; i++) {
            id = D_001D3C40[i];
            if (func_00148B40(D_001D3CC0, D_001D3D00, id, 8, &flags, 4) != 0) {
                return 1;
            }
            if ((flags & 3) == 3) {
                found = 1;
                D_001A2A64 = id;
                break;
            }
        }
        if (!found) {
            func_001532E0(&timer, &elapsed);
            if (elapsed > 0x17318) {
                return 1;
            }
            func_00153358(2);
            goto retry;
        }
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_00161BC8 */
