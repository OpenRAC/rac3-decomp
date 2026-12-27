#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_format.h"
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
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern char *str_copy_n(char *, char *, s32);
extern void mc_command_done();
extern void mc_command_done(void);

/* localdecomp:start func_0012E6D8 */


extern struct McClient mc_client_12E6D8;
extern struct McRequest mc_request;

/* Starts an asynchronous format of the memory card in a port and slot (probably; card command
   0x10). Returns 0 if sent, -100, -200 or -91 on failure. */
s32 mc_format(s32 port, s32 slot)
{
    if (mc_client_12E6D8.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request.port = port;
    mc_request.slot = slot;
    if (sif_call_rpc(&mc_client_12E6D8, 0x10, 1, &mc_request, 0x30, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 0x10;
    return 0;
}
/* localdecomp:end func_0012E6D8 */

/* localdecomp:start func_0012E7A8 */


extern struct McClient mc_client_12E7A8;
extern PadSifCommandHandlerMcNameRequest mc_name_request;

/* Starts an asynchronous delete of the named file on a memory card (probably; card command 0xF).
   Returns 0 if sent, -210 for an empty name, -100, -200 or -91 on other failures. */
s32 mc_delete(s32 port, s32 slot, char *name)
{
    if (mc_client_12E7A8.serve == 0) {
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
    mc_name_request.slot = slot;
    mc_name_request.name[0x3FF] = 0;
    mc_name_request.mode = 0;
    if (sif_call_rpc(&mc_client_12E7A8, 0xF, 1, &mc_name_request, 0x414, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 0xF;
    return 0;
}
/* localdecomp:end func_0012E7A8 */
