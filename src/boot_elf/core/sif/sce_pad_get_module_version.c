#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_get_module_version.h"
#include "cpu.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sce_pad_get_module_version(void);
extern s32 sce_pad_set_callback(s32);
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 sif_call_rpc();
extern int DIntr();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
extern u8 pad_rpc_clients[];

/* localdecomp:start func_0012FCE8 */
extern s32 pad_rpc_buffer_0012FCE8[];
extern u8 pad_rpc_clients_0012FCE8[];
/* Asks the IOP pad module for its version with RPC command 0x12. Returns the version word (major
   number in the high byte), or 0 if the call fails. */
s32 sce_pad_get_module_version(void) {
    s32 status;
    pad_rpc_buffer_0012FCE8[0] = 0x12;
    status = sif_call_rpc(pad_rpc_clients_0012FCE8, 1, 0, pad_rpc_buffer_0012FCE8, 0x80, pad_rpc_buffer_0012FCE8, 0x80, 0, 0);
    if (status < 0) {
        return 0;
    }
    return pad_rpc_buffer_0012FCE8[3];
}
/* localdecomp:end func_0012FCE8 */

/* localdecomp:start func_0012FD50 */

extern s32 pad_callback;
extern struct PadRpcBuffer pad_rpc_buffer_0012FD50;
extern void *pad_callback_gp;

/* Installs the function called when the IOP pad module sends its notification, or removes it
   when callback is 0, telling the module through RPC command 0x18. Returns the previous
   function. */
s32 sce_pad_set_callback(s32 callback) {
    s32 previous;
    s32 interrupts_were_on;
    struct PadRpcBuffer *packet;

    previous = pad_callback;
    if (callback == 0) {
        packet = &pad_rpc_buffer_0012FD50;
        packet->command = 0x18;
        pad_callback = 0;
        packet->port = 0;
        while (sif_call_rpc(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    if (previous == 0) {
        packet = &pad_rpc_buffer_0012FD50;
        packet->command = 0x18;
        packet->port = 1;
        while (sif_call_rpc(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        }
    }
    interrupts_were_on = DIntr();
    /* The caller's gp is saved so the handler can restore it around the callback. */
    pad_callback_gp = CpuGp();
    pad_callback = callback;
    if (interrupts_were_on == 1) {
        EIntr();
    }
    return previous;
}
/* localdecomp:end func_0012FD50 */
