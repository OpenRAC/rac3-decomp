#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern volatile int cd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_completed_command;
extern s32 signal_sema_syscall(s32);
extern volatile s32 cd_ncmd_semaphore;
extern s32 cd_debug_level;
extern struct CdNcmdClient cd_ncmd_client;
extern void cache_write_back();
extern s32 sif_call_rpc();
extern int cd_debug_level;
extern int kprintf();
extern int signal_sema_syscall();

/* localdecomp:start func_0012BA20 */
typedef struct CdReadPacket {
    s32 lsn;
    s32 sectors;
    s32 buf;
    u8 mode[3];
    u8 pad_f;
    void *dma;
    void *result;
} CdReadPacket;
extern volatile s32 cd_read_flags;
extern CdReadPacket cd_read_packet;
extern u8 cd_read_end_buffer[];
extern s32 cd_read_result;
extern char cd_read_call_message[];
extern char cd_read_end_message[];

/* Starts reading sectors from the disc, beginning at sector lsn, into buf. mode holds the retry
   count, spindle control and data pattern; the pattern sets the sector size (2048, 2328 or 2340
   bytes). Returns 1 if the read was queued and 0 otherwise. */
s32 sce_cd_read(s32 lsn, s32 sectors, s32 buf, u8 *mode)
{
    extern s32 cd_ncmd_disk_ready();
    extern s32 cd_ncmd_precheck();
    extern void cd_read_callback();
    CdReadPacket *cmd = &cd_read_packet;
    s32 size;

    if (!(cd_read_flags & 1)) {
        if (cd_ncmd_disk_ready() == 6) {
            return 0;
        }
    }
    if (!cd_ncmd_precheck(4)) {
        return 0;
    }
    cmd->lsn = lsn;
    cmd->sectors = sectors;
    cmd->buf = buf;
    cmd->mode[0] = mode[0];
    cmd->mode[1] = mode[1];
    cmd->mode[2] = mode[2];
    cmd->dma = cd_read_end_buffer;
    cmd->result = &cd_read_result;
    switch (mode[2]) {
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    case 0:
    default:
        size = sectors << 11;
        break;
    }
    cd_read_result = 0;
    if (!(cd_read_flags & 2)) {
        cache_write_back(buf, size);
    }
    cache_write_back(cd_read_end_buffer, 0x90);
    cache_write_back(cmd, 0x18);
    cache_write_back(&cd_read_result, 4);
    if (cd_debug_level > 0) {
        kprintf(cd_read_call_message);
    }
    cd_completed_command = 1;
    cdvd_busy = 1;
    if (sif_call_rpc(&cd_ncmd_client, 1, 1, cmd, 0x18, 0, 0, cd_read_callback, cd_read_end_buffer) < 0) {
        cd_completed_command = 0;
        cdvd_busy = 0;
        signal_sema_syscall(cd_ncmd_semaphore);
        return 0;
    }
    if (cd_debug_level > 0) {
        kprintf(cd_read_end_message);
    }
    return 1;
}
/* localdecomp:end func_0012BA20 */
