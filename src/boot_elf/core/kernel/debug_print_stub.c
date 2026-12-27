#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/debug_print_stub.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern void sif_init_rpc(s32);
extern s32 sif_bind_rpc(void *, s32, s32);
extern s32 sif_call_rpc();
extern int kprintf();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012E9B0 */
/* Does nothing. Library code passes it error messages, so it is a debug print that is compiled
   out. */
void debug_print_stub(void *a, ...) {
}
/* localdecomp:end func_0012E9B0 */

/* localdecomp:start func_0012E9D8 */
extern s32 mtap_client[];
extern s32 mtap_packet[];

/* Sends an address to the multitap module (RPC function 6), probably a buffer for it to fill.
   Returns the module's reply word, or 0 if the call fails. */
s32 mtap_set_buffer(s32 buffer_addr) {
    s32 status;
    mtap_packet[1] = buffer_addr;
    status = sif_call_rpc(mtap_client, 6, 0, mtap_packet, 0x80, mtap_packet, 0x80, 0, 0);
    if (status >= 0) {
        return mtap_packet[0];
    }
    return 0;
}
/* localdecomp:end func_0012E9D8 */

/* localdecomp:start func_0012EA38 */
extern struct MtapClient mtap_client_short;
extern u8 mtap_shared_buffer[];
extern char mtap_bind_failed_message[];
extern char mtap_version_mismatch_message[];
extern char mtap_version_format[];
extern int mtap_get_module_version(void);
extern void debug_print_stub();
extern s32 mtap_set_buffer();
extern s32 mem_set();

/* Initializes the multitap library: binds to the IOP module, checks that its version is 3.16 to
   3.31 and hands it the shared buffer. Returns 1 on success, 0 on failure. */
int mtap_init(void)
{
    int i;
    int version;

    sif_init_rpc(0);
    for (;;) {
        if (sif_bind_rpc(&mtap_client_short, 0x80000900, 0) < 0) {
            debug_print_stub(mtap_bind_failed_message);
            return 0;
        }
        if (mtap_client_short.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    version = mtap_get_module_version();
    if ((version >> 4) != 0x31) {
        kprintf(mtap_version_mismatch_message);
        kprintf(mtap_version_format, 3, 0x10, version >> 8, version & 0xFF);
        return 0;
    }
    mem_set(mtap_shared_buffer, 0, 0x80);
    mtap_set_buffer(mtap_shared_buffer);
    return 1;
}
/* localdecomp:end func_0012EA38 */
