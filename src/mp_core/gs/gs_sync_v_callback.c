#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_sync_v_callback */
extern void *gs_parameters(void);
extern void func_00126D00(int n);
extern void func_00125F60(int n, int id);
extern s32 func_00125F40();
extern void func_00126D68();
/* sce_gs_sync_v_callback: Replace the vertical blank callback on interrupt 2 or remove it for
 * a null callback. Return the previous callback. */
s32 sce_gs_sync_v_callback(s32 callback) {
    u8 *graphics;
    s32 previous;
    graphics = gs_parameters();
    previous = *(s32 *)(graphics + 8);
    if (callback == 0) {
        func_00126D00(2);
        func_00125F60(2, *(s32 *)(graphics + 0xC));
        *(s32 *)(graphics + 0xC) = 0;
        *(s32 *)(graphics + 8) = 0;
    } else {
        if (previous != 0) {
            func_00126D00(2);
            func_00125F60(2, *(s32 *)(graphics + 0xC));
        }
        *(s32 *)(graphics + 8) = callback;
        *(s32 *)(graphics + 0xC) = func_00125F40(2, callback, -1);
        func_00126D68(2);
    }
    return previous;
}
/* localdecomp:end sce_gs_sync_v_callback */
