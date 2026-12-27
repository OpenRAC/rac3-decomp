#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_init.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cd_scmd_semaphore;
extern void sif_init_rpc(s32);
extern s32 sif_bind_rpc(void *, s32, s32);
extern volatile s32 cd_ncmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_ncmd_bind_state;
extern void kprintf(const char *, ...);
extern volatile s32 cd_scmd_semaphore;
extern s32 cd_scmd_bind_state;
extern s32 cd_scmd_sync(s32);

/* localdecomp:start func_0012B300 */
/* libcdvd: init RPC bind, then the init call (mode 5 = exit); 2.9-ee-991111 */

extern s32 cd_init_in_progress;
extern s32 cd_read_flags;
extern s32 cd_initialized;
extern s32 cd_poweroff_handler_installed;
extern s32 D_0013F94C;
extern s32 cd_disk_ready_bind_state;
extern s32 cd_init_bind_state;
extern s32 cd_init_call_count;
extern struct CdScmdClient cd_init_client;
extern s32 cd_init_send_buffer;
extern s32 cd_scmd_receive_buffer[];
extern char cd_init_bind_error_format[];
extern char cd_exit_message[];
extern void cache_write_back(void *, s32);
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void cdvd_exit(void);
extern void cd_create_semaphores(void);
extern s32 cd_install_poweroff_handler(void);

/* Initializes the disc library, or shuts it down when mode is 5: binds the init server, sends
   mode and, except on shutdown, creates the semaphores and installs the poweroff handler.
   Returns 1 on success, 2 if a version word in the reply is below 0x200, and 0 if it cannot be
   done. */
s32 sce_cd_init(s32 mode) {
    s32 result;
    s32 init_result;
    s32 delay;
    s32 status;
    s32 version1;
    s32 version2;
    struct CdScmdReceiveBuffer *reply;

    if (cd_scmd_sync(1) != 0) {
        return 0;
    }
    sif_init_rpc(0);
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_init_in_progress = 1;
    D_0013F94C = -1;
    cd_ncmd_bind_state = -1;
    cd_scmd_bind_state = -1;
    cd_disk_ready_bind_state = -1;
    cd_init_bind_state = -1;
    cd_poweroff_handler_installed = -1;
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_read_flags = 0;
    cd_init_call_count++;
    while (1) {
        result = sif_bind_rpc(&cd_init_client, 0x80000592, 0);
        if (result < 0) {
            if (cd_debug_level > 0) {
                kprintf(cd_init_bind_error_format, result, cd_init_call_count);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (cd_init_client.serve != 0) {
            cd_init_bind_state = 0;
            cd_init_send_buffer = mode;
            cache_write_back(&cd_init_send_buffer, 4);
            reply = cd_scmd_receive_buffer;
            if (sif_call_rpc(&cd_init_client, 0, 0, &cd_init_send_buffer, 4, reply, 0x10, 0, 0) < 0) {
                /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
                *(volatile s32 *)&cd_init_in_progress = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    version1 = *(s32 *)((u32)&reply->unk_04 | 0x20000000);
    version2 = *(s32 *)((u32)&reply->unk_08 | 0x20000000);
    status = *(s32 *)((u32)&reply->unk_0C | 0x20000000);
    init_result = 1;
    if (status != 0xFF) {
        if (status == 0xFE) {
            cd_debug_level = 1;
        } else if (version1 / 256 < 2 || version2 / 256 < 2) {
            init_result = 2;
        }
    }
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_init_in_progress = 0;
    switch (mode) {
    case 5:
        if (cd_debug_level > 0) {
            kprintf(cd_exit_message);
        }
        cdvd_exit();
        cd_ncmd_semaphore = -1;
        cd_scmd_semaphore = -1;
        cdvd_callback_semaphore = -1;
        cd_initialized = 0;
        break;
    case 0:
    case 1:
    default:
        cd_create_semaphores();
        cd_install_poweroff_handler();
        cd_initialized = 1;
        break;
    }
    return init_result;
}
/* localdecomp:end func_0012B300 */
