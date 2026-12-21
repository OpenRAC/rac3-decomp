#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012BAC8 */
extern s32 mp_iop_heap_status[];
extern u8 mp_iop_heap_client[];
extern s32 mp_iop_heap_reply[];
extern s32 sce_sif_call_rpc();

/* iop_heap_query_6: Request heap statistic 6 after query 7 during startup. Return the reply,
 * zero when unbound or all bits set on failure. */
u32 func_0012BAC8(void) {
    s32 status;

    if (mp_iop_heap_status[0] < 0) {
        return 0;
    }
    status = sce_sif_call_rpc(mp_iop_heap_client, 6, 0, 0, 0, mp_iop_heap_reply, 4, 0, 0);
    if (status < 0) {
        return 0xFFFFFFFF;
    }
    return mp_iop_heap_reply[0];
}
/* localdecomp:end func_0012BAC8 */

/* localdecomp:start func_0012BB38 */
extern s32 sce_sif_call_rpc();
extern s32 mp_iop_heap_status[];
extern u8 mp_iop_heap_client[];
extern s32 mp_iop_heap_reply[];
/* iop_heap_query_7: Request heap statistic 7 without arguments. Return the reply, zero when
 * unbound or all bits set on failure. */
u32 func_0012BB38(void) {
    if (mp_iop_heap_status[0] < 0) {
        return 0;
    }
    if (sce_sif_call_rpc(mp_iop_heap_client, 7, 0, 0, 0, mp_iop_heap_reply, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return mp_iop_heap_reply[0];
}
/* localdecomp:end func_0012BB38 */
