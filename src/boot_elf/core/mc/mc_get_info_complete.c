#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_get_info_complete.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern void interrupt_signal_sema_syscall(s32);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern int mc_completion_semaphore;
extern s32 mc_completion_semaphore;

/* localdecomp:start func_0012E3A8 */
extern s32 *mc_info_type_out;
extern s32 *mc_info_free_out;
extern s32 *mc_info_format_out;
/* Completion callback for the card information request: copies the type, free space and format
   state from the reply block to whichever output pointers the caller gave, then signals
   completion. */
void mc_get_info_complete(u32 reply_addr) {
    struct McGetInfoReply *reply = (struct McGetInfoReply *)(reply_addr | 0x20000000);
    if (mc_info_type_out) *mc_info_type_out = reply->unk_00;
    if (mc_info_free_out) *mc_info_free_out = reply->unk_04;
    if (mc_info_format_out) *mc_info_format_out = reply->unk_90;
    interrupt_signal_sema_syscall(mc_completion_semaphore);
}
/* localdecomp:end func_0012E3A8 */
