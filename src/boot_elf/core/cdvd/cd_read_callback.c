#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_read_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 sce_cd_sync_s(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 cd_user_callback;
extern void *cd_callback_gp;
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_completed_command;
extern volatile int cd_callback_command;
extern int cd_user_callback;
extern void interrupt_signal_sema_syscall(s32);

/* localdecomp:start func_0012AB88 */
typedef struct CdReadReply {
    s32 size1;
    s32 size2;
    u8 *dst1;
    u8 *dst2;
    u8 src1[0x40];
    u8 src2[0x40];
} CdReadReply;

/* Completion handler for a disc read: copies up to two short byte runs from the reply to their
   destinations, through both the cached and uncached addresses, then finishes the command. */
void cd_read_callback(void *arg)
{
    extern void cd_ncmd_callback(s32 *);
    CdReadReply *data;
    u8 *dst;
    u8 *uncached_dst;
    s32 i;

    data = (CdReadReply *)((u32)arg | 0x20000000);
    if (data->size1 > 0) {
        uncached_dst = (u8 *)((u32)data->dst1 | 0x20000000);
        dst = data->dst1;
        for (i = 0; i < data->size1; i++) {
            dst[i] = uncached_dst[i] = data->src1[i];
        }
    }
    if (data->size2 > 0) {
        uncached_dst = (u8 *)((u32)data->dst2 | 0x20000000);
        dst = data->dst2;
        for (i = 0; i < data->size2; i++) {
            dst[i] = uncached_dst[i] = data->src2[i];
        }
    }
    cd_ncmd_callback((s32 *)&cd_completed_command);
}
/* localdecomp:end func_0012AB88 */
