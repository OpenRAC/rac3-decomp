#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_alloc_sys_memory.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);
extern u8 iop_library_version[];
extern s32 mem_compare();

/* localdecomp:start func_00123B98 */
extern s32 iop_heap_bound_00123B98[];
extern s32 D_00156480_00123B98[];
extern s32 iop_heap_rpc_client_00123B98[];
extern s32 iop_heap_reply_00123B98[];
extern s32 sif_call_rpc();

/* Calls function 4 of the IOP heap server with size, mode and address, probably to allocate IOP
   memory, and returns the reply. Returns 0 if the server is not bound or the call fails. */
s32 sce_sif_alloc_sys_memory(s32 mode, s32 size, s32 address) {
    s32 result;
    if (iop_heap_bound_00123B98[0] < 0) {
        return 0;
    }
    D_00156480_00123B98[0] = size;
    D_00156480_00123B98[1] = mode;
    D_00156480_00123B98[2] = address;
    result = sif_call_rpc(iop_heap_rpc_client_00123B98, 4, 0, D_00156480_00123B98, 0xC, iop_heap_reply_00123B98, 4, 0, 0);
    if (result >= 0) {
        return iop_heap_reply_00123B98[0];
    }
    return 0;
}
/* localdecomp:end func_00123B98 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00123C18);

/* localdecomp:start func_00123C20 */
extern s32 iop_heap_bound[];
extern u8 iop_heap_rpc_client[];
extern s32 iop_heap_reply[];

/* Calls function 6 of the IOP heap server with no arguments and returns the reply. Returns 0 if
   the server is not bound and 0xFFFFFFFF if the call fails. */
u32 func_00123C20(void) {
    s32 result;

    if (iop_heap_bound[0] < 0) {
        return 0;
    }
    result = sif_call_rpc(iop_heap_rpc_client, 6, 0, 0, 0, iop_heap_reply, 4, 0, 0);
    if (result < 0) {
        return 0xFFFFFFFF;
    }
    return iop_heap_reply[0];
}
/* localdecomp:end func_00123C20 */

/* localdecomp:start func_00123C90 */
/* Calls function 7 of the IOP heap server with no arguments and returns the reply. Returns 0 if
   the server is not bound and 0xFFFFFFFF if the call fails. */
u32 func_00123C90(void) {
    if (iop_heap_bound[0] < 0) {
        return 0;
    }
    if (sif_call_rpc(iop_heap_rpc_client, 7, 0, 0, 0, iop_heap_reply, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return iop_heap_reply[0];
}
/* localdecomp:end func_00123C90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00123D00);

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00123D08);

/* localdecomp:start func_00123D10 */

extern s32 loadfile_bound[];
extern u8 loadfile_rpc_client[];
extern u8 loadfile_server_version[];
extern u8 loadfile_buffer[];
extern s32 sif_bind_rpc(void *, u32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} LoadfileRpcClientData;


/* Binds to the IOP module loader (RPC id 0x80000006) if not yet bound and reads its 4-byte
   version. Returns 0, -1 if binding fails, or 0xFFFEFFFF if the version request fails. */
s32 lf_bind(void)
{
    s32 i;

    if (loadfile_bound[0] < 0) {
        for (;;) {
            if (sif_bind_rpc(loadfile_rpc_client, 0x80000006, 0) < 0) {
                return -1;
            }
            if (((LoadfileRpcClientData *)loadfile_rpc_client)->unk_24 != 0) {
                loadfile_bound[0] = 0;
                if (sif_call_rpc(loadfile_rpc_client, 0xFF, 0, 0, 0, loadfile_buffer, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                *(ModuleLoaderVersion *)loadfile_server_version = *(ModuleLoaderVersion *)loadfile_buffer;
                return 0;
            }
            i = 0x100000;
            while (--i != -1) {
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00123D10 */

/* localdecomp:start func_00123E10 */
extern s32 loadfile_version_alt;
extern s32 mem_compare(void *, s32, s32);

/* Compares the module loader's 4-byte version with the two expected versions (`iop_library_version` and
   `loadfile_version_alt`). Returns 1 only if all three differ from one another, otherwise 0. */
s32 module_loader_version_mismatch(void) {
    s32 mismatch = 0;
    u8 *expected_version = iop_library_version;

    if (mem_compare(loadfile_server_version, (s32)expected_version, 4) != 0) {
        if (mem_compare(loadfile_server_version, loadfile_version_alt, 4) != 0) {
            mismatch = mem_compare(expected_version, loadfile_version_alt, 4) != 0;
        }
    }
    return mismatch;
}
/* localdecomp:end func_00123E10 */
