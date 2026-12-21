#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    void *source;
    void *destination;
    s32 size;
    s32 flags;
} ModuleTransfer;

extern s32 func_00126620(ModuleTransfer *, s32);
extern s32 func_00126600(s32);
extern s32 sce_sif_load_module_buffer(void *, s32, void *);

/* localdecomp:start net_load_iop_module */
/* net_load_iop_module: Transfer size bytes from source to the IOP destination and start the
 * module with args of length argSize. Return the loader result or -1 if the transfer did not
 * start. */
s32 net_load_iop_module(void *source, s32 size, void *destination, s32 argSize, void *args)
{
    ModuleTransfer transfer;
    s32 transferId;
    s32 result = -1;

    transfer.source = source;
    transfer.destination = destination;
    transfer.size = size;
    transfer.flags = 0;
    transferId = func_00126620(&transfer, 1);
    if (transferId) {
        while (func_00126600(transferId) >= 0) {
        }
        result = sce_sif_load_module_buffer(destination, argSize, args);
    }
    return result;
}
/* localdecomp:end net_load_iop_module */

extern long timer_ticks(void);
extern long func_00130760(long, long);

/* localdecomp:start net_input_clock */
/* net_input_clock: Return elapsed milliseconds for keyboard repeat timing by dividing the tick
 * count by 0x24000. */
long net_input_clock(void)
{
    return func_00130760(timer_ticks(), 0x24000);
}
/* localdecomp:end net_input_clock */
