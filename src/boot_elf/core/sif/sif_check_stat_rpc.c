#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 fd;
    s32 count;
    u32 len;
    s32 unk_0C;
    u8 *ptr;
    u8 *buf;
    ByteRing *ring;
} SifCheckStatRpcTtyState;
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00122A10 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 rec_id;
    /* 0x14 */ u8 pad2[4];
    /* 0x18 */ s32 rpc_id;
} SifCheckStatRpcSifRpcPacketStatusView;
typedef struct {
    /* 0x00 */ SifCheckStatRpcSifRpcPacketStatusView *packet;
    /* 0x04 */ s32 rpc_id;
} SifCheckStatRpcSifRpcClientPacketView;
/* Returns 1 while the client's last RPC request is still pending, meaning its packet is in use
   and carries the same sequence number, otherwise 0. */
s32 sif_check_stat_rpc(SifCheckStatRpcSifRpcClientPacketView *client) {
    SifCheckStatRpcSifRpcPacketStatusView *packet = client->packet;
    if (packet == 0 || client->rpc_id != packet->rpc_id || !(packet->rec_id & 1)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_00122A10 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00122A50);

LINKER_REMNANT("asm/boot_elf/remnants", func_00122A60);
