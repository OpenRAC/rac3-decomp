#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/sif_types.h"
#include "structs/globals_system.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 sce_cd_sync_s(s32);
extern volatile int cdvd_busy;
extern s32 cd_debug_level;
extern struct CdNcmdClient cd_ncmd_client;

/* localdecomp:start func_0012B098 */
extern u8 cd_ncmd_wait_message[];
extern s32 sif_check_stat_rpc(void *);
extern s32 kernel_delay_thread(s32);
/* Waits for or polls the current disc command. With mode 0 it blocks until the command and its
   RPC have finished and returns 0; otherwise it returns 1 if still busy and 0 if not. */
s32 sce_cd_sync_s(s32 poll) {
    if (poll == 0) {
        if (cd_debug_level > 0) {
            kprintf(cd_ncmd_wait_message);
        }
        while (cdvd_busy != 0 || sif_check_stat_rpc(&cd_ncmd_client) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    if (cdvd_busy != 0 || sif_check_stat_rpc(&cd_ncmd_client) != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0012B098 */
