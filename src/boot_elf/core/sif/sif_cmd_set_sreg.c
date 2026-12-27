#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_cmd_set_sreg.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00121860 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 index;
    /* 0x14 */ s32 value;
} SifSetSregPacket;
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 *sregs;
} SifSregCmdData;
/* Built-in SIF command handler that stores the packet's value in the software register whose
   index the packet gives. */
void sif_cmd_set_sreg(SifSetSregPacket *packet, SifSregCmdData *cmd_data) {
    cmd_data->sregs[packet->index] = packet->value;
}
/* localdecomp:end func_00121860 */

/* localdecomp:start func_00121880 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 unk_10;
} SifChangeAddrPacket;
typedef struct {
    /* 0x00 */ u8 pad[0x8];
    /* 0x08 */ s32 unk_08;
} SifAddrCmdData;
/*
 * Built-in SIF command handler that records the address carried by the packet in the command data,
 * the address of the other processor's receive buffer.
 */
void sif_cmd_change_addr(SifChangeAddrPacket *packet, SifAddrCmdData *cmd_data) {
    cmd_data->unk_08 = packet->unk_10;
}
/* localdecomp:end func_00121880 */

/* localdecomp:start func_00121890 */
extern s32 sif_sreg[];
/* Returns SIF software register i. */
s32 sif_get_sreg(s32 index) {
    return sif_sreg[index];
}
/* localdecomp:end func_00121890 */

LINKER_REMNANT("asm/boot_elf/remnants", func_001218A8);

LINKER_REMNANT("asm/boot_elf/remnants", func_001218B0);
