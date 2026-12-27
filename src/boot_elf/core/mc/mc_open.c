#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_open.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 sif_call_rpc();
extern int signal_sema_syscall();
extern int poll_sema_syscall();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern int mc_command_semaphore;

/* localdecomp:start func_0012DCA0 */


extern struct McClient mc_client;
extern PadSifCommandHandlerMcNameRequest mc_name_request;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern char *str_copy_n(char *, char *, s32);
extern void mc_command_done();

/* Starts opening a file on a memory card without waiting for the result. Returns 0 if the
   request was queued, -100 if the library is not initialized, -200 if another command is in
   progress, -210 for an empty name and -91 if sending fails. */
s32 mc_open(s32 port, s32 slot, char *name, s32 mode)
{
    if (mc_client.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -210;
    }
    str_copy_n(mc_name_request.name, name, 0x3FF);
    mc_name_request.port = port;
    mc_name_request.mode = mode;
    mc_name_request.slot = slot;
    mc_name_request.name[0x3FF] = 0;
    if (sif_call_rpc(&mc_client, 2, 1, &mc_name_request, 0x414, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 2;
    return 0;
}
/* localdecomp:end func_0012DCA0 */
