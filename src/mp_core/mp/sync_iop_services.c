#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sync_iop_services */
#include "vu0.h"
extern void func_0012BB38(void);
extern void func_0012BAC8(void);

/* mp_sync_iop_services: Issue RPC operations 7 and 6 in sequence during startup. Ignore both
   results. */
void mp_sync_iop_services(void) {
    func_0012BB38();
    func_0012BAC8();
}
/* localdecomp:end mp_sync_iop_services */

/* localdecomp:start mp_transfer_iop_module */
extern s32 func_00126620();
extern s32 func_00126600();
extern s32 sce_sif_load_module_buffer();
extern void mp_sync_iop_services(void);
/* mp_transfer_iop_module: DMA size bytes from source to the IOP destination, then load the
   module with the argument buffer and length. Return the loader result or -1 if submission
   failed. */
s32 mp_transfer_iop_module(s32 source, s32 size, s32 destination, s32 argSize, s32 args) {
    s32 transfer[4];
    s32 handle;
    s32 result;
    result = -1;
    transfer[0] = source;
    transfer[1] = destination;
    transfer[2] = size;
    transfer[3] = 0;
    handle = func_00126620(transfer, 1);
    if (handle != 0) {
        do {} while (func_00126600(handle) >= 0);
        result = sce_sif_load_module_buffer(destination, argSize, args);
    }
    mp_sync_iop_services();
    return result;
}
/* localdecomp:end mp_transfer_iop_module */
