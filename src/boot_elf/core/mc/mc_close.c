#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_close.h"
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
extern struct McClient mc_client;
extern u8 mc_request[];
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern void mc_command_done();

/* localdecomp:start func_0012DE00 */

/* Starts an asynchronous close of a memory card file. Returns 0 if sent, -100 if the library is
   not bound, -200 if another card command is pending, -91 if the RPC call fails. */
int mc_close(int fd)
{
    if (mc_client.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    *(int *)mc_request = fd;
    if (sif_call_rpc(&mc_client, 3, 1, mc_request, 0x30, mc_result_buffer, 4, mc_command_done, 0)) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 3;
    return 0;
}
/* localdecomp:end func_0012DE00 */

/* localdecomp:start func_0012DEC0 */

extern struct McClient mc_client_0012DEC0;
extern struct McRequest mc_request_0012DEC0;
extern void mc_command_done(void);

/* Starts an asynchronous seek in a memory card file; origin probably selects start, current
   position or end. Returns 0 or the same negative errors as the other card requests (-100, -200,
   -91). */
s32 mc_seek(s32 fd, s32 offset, s32 origin) {
    if (mc_client_0012DEC0.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request_0012DEC0.unk_00 = fd;
    mc_request_0012DEC0.want_free = offset;
    mc_request_0012DEC0.head_size = origin;
    if (sif_call_rpc(&mc_client_0012DEC0, 4, 1, &mc_request_0012DEC0, 0x30, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 4;
    return 0;
}
/* localdecomp:end func_0012DEC0 */
