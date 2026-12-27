#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_init.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern int create_sema_syscall();
extern s32 signal_sema_syscall(s32);
extern s32 sif_bind_rpc(void *, s32, s32);
extern s32 sif_call_rpc();
extern int kprintf();
extern int signal_sema_syscall();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012DA60 */
extern int mc_command_semaphore;
extern int mc_completion_semaphore;
extern char mc_command_semaphore_name[];
extern char mc_completion_semaphore_name[];
extern char mc_bind_error_message[];
extern char mc_old_mcserv_message[];
extern char mc_old_mcman_message[];
extern struct McClient mc_client;
extern u8 mc_request[];
extern int mc_result_buffer[];
extern int delete_sema_syscall();
extern int wait_sema_syscall();
extern int mc_sync();
extern int sif_init_rpc();

/* Initializes the memory card library: creates its semaphores, binds the I/O processor's card
   server and checks the module versions. Returns the server's result, or a negative code if
   setup fails or a module is too old (-120, -121). */
int mc_init(void)
{
    McSemaphoreParams sema;
    int bind_tries;
    int spin;
    int result;

    bind_tries = 0;
    if (mc_command_semaphore < 0) {
        sema.init_count = 1;
        sema.max_count = 1;
        sema.option = (u32)mc_command_semaphore_name;
        mc_command_semaphore = create_sema_syscall(&sema);
        if (mc_command_semaphore == -1) {
            return -101;
        }
        sema.max_count = 1;
        sema.init_count = 0;
        sema.option = (u32)mc_completion_semaphore_name;
        mc_completion_semaphore = create_sema_syscall(&sema);
        if (mc_completion_semaphore == -1) {
            delete_sema_syscall(mc_command_semaphore);
            mc_command_semaphore = -1;
            return -101;
        }
    }
    mc_sync(0, 0, 0);
    wait_sema_syscall(mc_command_semaphore);
    sif_init_rpc(0);
    for (;;) {
        if (sif_bind_rpc(&mc_client, 0x80000400, 0) < 0) {
            kprintf(mc_bind_error_message);
            for (;;) {
            }
        }
        if (mc_client.serve != 0) {
            break;
        }
        spin = 0x100000;
        while (--spin) {
        }
        bind_tries++;
        if (bind_tries >= 0x200) {
            kprintf(mc_bind_error_message);
            return -91;
        }
    }
    result = sif_call_rpc(&mc_client, 0xFE, 0, mc_request, 0x30, mc_result_buffer, 0xC, 0, 0);
    signal_sema_syscall(mc_command_semaphore);
    if (result < 0) {
        mc_client.serve = 0;
        return -91;
    }
    if (mc_result_buffer[1] < 0x20A) {
        kprintf(mc_old_mcserv_message);
        mc_client.serve = 0;
        return -120;
    }
    if (mc_result_buffer[2] < 0x20E) {
        kprintf(mc_old_mcman_message);
        mc_client.serve = 0;
        return -121;
    }
    return mc_result_buffer[0];
}
/* localdecomp:end func_0012DA60 */
