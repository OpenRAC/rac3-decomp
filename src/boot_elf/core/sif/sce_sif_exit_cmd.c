#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_exit_cmd.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 sif_cmd_initialized[];
extern s32 sif_cmd_dma_handler_id[];
extern FsNewIobSifCmdData sif_cmd_data;

/* localdecomp:start func_00121B38 */
extern s32 mask_dma_interrupt_boot(s32);
extern s32 remove_dmac_handler_syscall(s32, s32);
/* Shuts down SIF commands: disables DMA channel 5, removes its handler and clears the
   initialized flag. */
void sceSifExitCmd(void) {
    mask_dma_interrupt_boot(5);
    remove_dmac_handler_syscall(5, sif_cmd_dma_handler_id[0]);
    sif_cmd_initialized[0] = 0;
}
/* localdecomp:end func_00121B38 */

#include "cpu.h"
/* localdecomp:start func_00121B70 */
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ void *c;
} E_00121B70;
/* Registers a SIF command handler and its data for a command id, saving the caller's $gp with
   it. Ids with the top bit set go in the system table, others in the user table. */
void sif_add_cmd_handler(s32 cmd_id, s32 handler, s32 data) {
    if (cmd_id < 0) {
        u32 index = cmd_id & 0x7FFFFFFF;
        E_00121B70 *table = sif_cmd_data.table;
        table[index].a = handler;
        table[index].b = data;
        ((E_00121B70 *)sif_cmd_data.table)[index].c = CpuGetGp();
    } else {
        E_00121B70 *table = (E_00121B70 *)sif_cmd_data.table2;
        table[cmd_id].a = handler;
        table[cmd_id].b = data;
        ((E_00121B70 *)sif_cmd_data.table2)[cmd_id].c = CpuGetGp();
    }
}
/* localdecomp:end func_00121B70 */

/* localdecomp:start func_00121BE8 */
extern SifCmdHandlerEntry *sif_cmd_system_table_ptr[];
extern SifCmdHandlerEntry *sif_cmd_user_table_ptr[];
/* Removes the SIF command handler for a command id by clearing its function pointer. Ids with
   the top bit set are in the system table. */
void sif_remove_cmd_handler(s32 cmd_id) {
    if (cmd_id < 0) {
        sif_cmd_system_table_ptr[0][cmd_id & 0x7FFFFFFF].a = 0;
    } else {
        sif_cmd_user_table_ptr[0][cmd_id].a = 0;
    }
}
/* localdecomp:end func_00121BE8 */
