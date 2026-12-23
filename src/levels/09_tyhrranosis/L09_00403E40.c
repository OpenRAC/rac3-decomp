#include "common.h"

/* localdecomp:start func_L09_00403E40 */
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern u8 *D_L09_001DF884;
__asm__(".extern D_L09_001DF884, 16");

/* Writes value to byte +0x20 of the data of the D_L09_001DF884 entry that the view record for
   player currently refers to (probably a setting of the active camera). */
void func_L09_00403E40(s32 player, s32 value) {
    u8 *view = D_L09_001E2B80 + player * 1120;
    u8 *source = *(u8 **)(view + 0x50);
    s16 entry_index = *(s16 *)(source + 0x84);
    u8 *entry = (u8 *)((entry_index << 5) + (s32)D_L09_001DF884);
    u8 *data = *(u8 **)(entry + 0x1C);
    *(u8 *)(data + 0x20) = value;
}
/* localdecomp:end func_L09_00403E40 */
