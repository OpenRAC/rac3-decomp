#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_read_complete.h"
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

/* localdecomp:start func_0012DFA0 */
typedef struct McReadEndData {
    s32 head_size;
    s32 tail_size;
    u8 *head_dest;
    u8 *tail_dest;
    u8 head_bytes[0x40];
    u8 tail_bytes[0x40];
} McReadEndData;
extern s32 mc_completion_semaphore;

/* Completion callback for a memory card read. Copies the unaligned leading and trailing bytes
   returned in the reply block into the destination buffer, then signals that the command has
   finished. */
void mc_read_complete(u32 reply_addr) {
    extern void interrupt_signal_sema_syscall(s32);
    /* Bit 29 selects the uncached view of memory, so the data written by the IOP is read
       directly. */
    McReadEndData *reply = (McReadEndData *)(reply_addr | 0x20000000);
    u8 *dest;
    u8 *dest_uncached;
    s32 i;

    if (reply->head_size != 0) {
        dest = reply->head_dest;
        dest_uncached = (u8 *)((u32)dest | 0x20000000);
        for (i = 0; i < reply->head_size; i++) {
            u8 byte = reply->head_bytes[i];
            *dest++ = byte;
            *dest_uncached++ = byte;
        }
    }
    if (reply->tail_size != 0) {
        dest = reply->tail_dest;
        dest_uncached = (u8 *)((u32)dest | 0x20000000);
        for (i = 0; i < reply->tail_size; i++) {
            u8 byte = reply->tail_bytes[i];
            *dest++ = byte;
            *dest_uncached++ = byte;
        }
    }
    interrupt_signal_sema_syscall(mc_completion_semaphore);
}
/* localdecomp:end func_0012DFA0 */
