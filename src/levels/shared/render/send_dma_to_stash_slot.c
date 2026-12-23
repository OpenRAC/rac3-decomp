#include "common.h"

typedef struct {
    u8 *base;
    s32 count;
    s32 pad[2];
} E_004AD678;
extern E_004AD678 D_L01_0023B2E0[];

/* localdecomp:start func_L01_004B1160 */
extern int func_0011F1E0(int *dma, int flag);
/* from rac2-decomp's func_002EEE50 */
int func_L01_004B1160(int source, unsigned int slot, int first, int count)
{
    int transfer[4];
    if (slot >= 64 || D_L01_0023B2E0[slot].count == 0)
        return -3;
    if (D_L01_0023B2E0[slot].count < first + count)
        return -1;
    transfer[0] = source;
    transfer[1] = (int)(D_L01_0023B2E0[slot].base + first * 16);
    transfer[2] = count * 16;
    transfer[3] = 0;
    func_0011F1E0(transfer, 1);
    return 0;
}
/* localdecomp:end func_L01_004B1160 */

/* localdecomp:start func_L01_004B11E0 */
extern s32 D_001D4B08;
extern s32 func_L01_004B12F0(u32);
extern s32 func_00122810(void *, s32, s32, u8 **, s32, u8 *, s32, s32, s32);
/* Reads `count` quadwords (the whole slot if -1) from IOP stash slot `slot`, starting at
   quadword `first`, into `dest`, in pieces of at most 0xFFFF. Returns 0, -3 for a bad slot or -1
   for a range past its end. */
s32 func_L01_004B11E0(u8 *dest, u32 slot, s32 first, s32 count, s32 rpc_mode) {
    u8 *address;
    s32 chunk;
    s32 bytes;
    if (count == -1) {
        count = func_L01_004B12F0(slot);
    }
    if (slot >= 64 || D_L01_0023B2E0[slot].count == 0) {
        return -3;
    }
    if (D_L01_0023B2E0[slot].count < first + count) {
        return -1;
    }
    address = D_L01_0023B2E0[slot].base + first * 16;
    while (count != 0) {
        chunk = count;
        if (chunk > 0xFFFF) {
            chunk = 0xFFFF;
        }
        bytes = chunk * 16;
        func_00122810(&D_001D4B08, 1, rpc_mode, &address, 16, dest, bytes, 0, 0);
        count -= chunk;
        dest += bytes;
        address += bytes;
    }
    return 0;
}
/* localdecomp:end func_L01_004B11E0 */

/* localdecomp:start func_L01_004B12F0 */
/* from rac2-decomp's func_002EEFE0 */
s32 func_L01_004B12F0(u32 arg0) {
    if (arg0 >= 0x40) {
        return -3;
    }
    return D_L01_0023B2E0[arg0].count;
}
/* localdecomp:end func_L01_004B12F0 */
