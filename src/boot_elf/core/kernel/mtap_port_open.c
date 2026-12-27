#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/mtap_port_open.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int mtap_get_module_version(void);
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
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
extern s32 mtap_client[];
extern s32 mtap_packet[];
extern struct MtapClient mtap_client_short;
extern void debug_print_stub();

/* localdecomp:start func_0012EB40 */
extern u8 mtap_packet_short[];
extern u8 mtap_port_open_error_message[];
/* Opens a multitap port through the IOP module. Returns the module's result, or 0 if the RPC
   call fails. */
s32 mtap_port_open(void *port) {
    struct CdScmdSendBuffer *packet;
    s32 r;
    s32 v;
    *(void **)mtap_packet_short = port;
    packet = (struct CdScmdSendBuffer *)mtap_packet_short;
    if (sif_call_rpc(&mtap_client_short, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        debug_print_stub(mtap_port_open_error_message);
        return 0;
    }
    return packet->port;
}
/* localdecomp:end func_0012EB40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012EBB0);

/* localdecomp:start func_0012EBB8 */
extern s32 mtap_packet_0012EBB8[];
extern u8 mtap_client_0012EBB8[];
extern u8 D_00151AC0_0012EBB8[];
/* Asks the multitap module about the connection on a port, probably whether a multitap is
   plugged in. Returns the module's result, or 0 if the RPC call fails. */
s32 mtap_get_connection(s32 port) {
    s32 status;
    mtap_packet_0012EBB8[0] = port;
    status = sif_call_rpc(mtap_client_0012EBB8, 3, 0, mtap_packet_0012EBB8, 0x80, mtap_packet_0012EBB8, 0x80, 0, 0);
    if (status < 0) {
        debug_print_stub(D_00151AC0_0012EBB8);
        return 0;
    }
    return mtap_packet_0012EBB8[1];
}
/* localdecomp:end func_0012EBB8 */

/* localdecomp:start func_0012EC28 */
extern u8 mtap_module_version_error_message[];

/* Returns the version of the multitap IOP module, or 0 if the RPC call fails. */
s32 mtap_get_module_version(void) {
    s32 status;
    status = sif_call_rpc(mtap_client, 5, 0, mtap_packet, 0x80, mtap_packet, 0x80, 0, 0);
    if (status < 0) {
        debug_print_stub(mtap_module_version_error_message);
        return 0;
    }
    return mtap_packet[0];
}
/* localdecomp:end func_0012EC28 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012EC8C);

/* localdecomp:start func_0012EC90 */

extern s32 pad_library_active;
extern s32 pad_debug_enabled;
extern CdScmdClientView pad_rpc_clients[];
extern char pad_version_mismatch_message[];
extern char pad_version_format[];
extern s32 sce_pad_get_module_version(void);
extern s32 pad_init_module(s32);

/* Initializes the controller pad library: binds both IOP pad servers, requires a module of major
   version 4 and then runs `pad_init_module`. Returns its result, or 0 on a version mismatch. */
s32 sce_pad_init(s32 mode) {
    s32 i;
    s32 version;

    pad_library_active = 1;
    while (1) {
        sif_bind_rpc(&pad_rpc_clients[0], 0x80000100, 0);
        if (pad_rpc_clients[0].serve != 0) {
            break;
        }
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    while (1) {
        sif_bind_rpc(&pad_rpc_clients[1], 0x80000101, 0);
        if (pad_rpc_clients[1].serve != 0) {
            break;
        }
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    version = sce_pad_get_module_version();
    if ((version >> 8) != 4) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_version_mismatch_message);
            kprintf(pad_version_format, 4, 0, version >> 8, version & 0xFF);
        }
        return 0;
    }
    return pad_init_module(mode);
}
/* localdecomp:end func_0012EC90 */
