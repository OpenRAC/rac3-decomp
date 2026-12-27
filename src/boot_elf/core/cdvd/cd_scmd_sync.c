#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_scmd_sync.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern volatile int cd_scmd_semaphore;
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void sif_init_rpc(s32);
extern s32 cd_debug_level;

/* localdecomp:start func_0012B138 */
extern s32 cd_debug_level_0012B138[];
extern u8 cd_scmd_client_0012B138[];
extern char D_00151408_0012B138[];
extern s32 sif_check_stat_rpc(void *);
extern s32 kernel_delay_thread(s32);
extern void kprintf(const char *, ...);

/* Waits for or polls the disc S command RPC. With flag 0 it blocks until the call finishes and
   returns 0; otherwise it returns the RPC's busy status. */
s32 cd_scmd_sync(s32 poll) {
    if (poll == 0) {
        if (cd_debug_level_0012B138[0] > 0) {
            kprintf(D_00151408_0012B138);
        }
        while (sif_check_stat_rpc(cd_scmd_client_0012B138) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    return sif_check_stat_rpc(cd_scmd_client_0012B138);
}
/* localdecomp:end func_0012B138 */

/* localdecomp:start func_0012B1A8 */

extern volatile s32 cd_scmd_semaphore;
extern s32 cd_scmd_current_command;
extern s32 cd_scmd_bind_state;
extern struct CdScmdClient cd_scmd_client_0012B1A8;
extern char cd_scmd_sema_fail_format[];
extern char cd_scmd_bind_error_message[];
extern void cd_create_semaphores(void);
extern s32 cd_scmd_sync(s32);
extern s32 sif_bind_rpc(struct CdScmdClient *, u32, s32);

/* Prepares to send a disc S command: takes the S command semaphore, checks that no call is in
   progress and binds the RPC server on first use. Returns 1 with the semaphore held, or 0 if the
   library is busy. */
s32 cd_scmd_precheck(s32 command) {
    s32 delay;

    cd_create_semaphores();
    if (cd_scmd_semaphore != poll_sema_syscall(cd_scmd_semaphore)) {
        if (cd_debug_level > 0) {
            kprintf(cd_scmd_sema_fail_format, command, cd_scmd_current_command);
        }
        return 0;
    }
    cd_scmd_current_command = command;
    if (cd_scmd_sync(1) != 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        return 0;
    }
    sif_init_rpc(0);
    if (cd_scmd_bind_state >= 0) {
        return 1;
    }
    while (1) {
        if (sif_bind_rpc(&cd_scmd_client_0012B1A8, 0x80000593, 0) < 0) {
            if (cd_debug_level > 0) {
                kprintf(cd_scmd_bind_error_message);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (cd_scmd_client_0012B1A8.serve != 0) {
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    cd_scmd_bind_state = 0;
    return 1;
}
/* localdecomp:end func_0012B1A8 */
