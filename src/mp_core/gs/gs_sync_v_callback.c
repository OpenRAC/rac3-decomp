#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_sync_v_callback */
extern void *gs_parameters(void);
extern void func_00126D00(int n);
extern void func_00125F60(int n, int id);
extern s32 func_00125F40();
extern void func_00126D68();
/*
 * Replace the vertical blank callback on interrupt 2 or remove it for a null callback. Return the
 * previous callback.
 */
s32 sce_gs_sync_v_callback(s32 callback) {
    struct SceGsSyncVCallbackGraphics *graphics;
    s32 previous;
    graphics = gs_parameters();
    previous = graphics->unk_08;
    if (callback == 0) {
        func_00126D00(2);
        func_00125F60(2, graphics->unk_0C);
        graphics->unk_0C = 0;
        graphics->unk_08 = 0;
    } else {
        if (previous != 0) {
            func_00126D00(2);
            func_00125F60(2, graphics->unk_0C);
        }
        graphics->unk_08 = callback;
        graphics->unk_0C = func_00125F40(2, callback, -1);
        func_00126D68(2);
    }
    return previous;
}
/* localdecomp:end sce_gs_sync_v_callback */
