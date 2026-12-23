#include "common.h"

/* localdecomp:start func_L22_003B6C58 */
extern s16 *D_L22_0021CC60[];
extern u8 *D_L22_001DFD9C;
__asm__(".extern D_L22_001DFD9C, 16");
extern s32 D_L22_001DFDD8;

/* Walks the moby group named by byte +0x21 and sets the word at pvars +0x45C to 1 on every
   member of the same class as this moby. */
void func_L22_003B6C58(u8 *moby) {
    s16 *member_ref;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    member_ref = D_L22_0021CC60[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L22_001DFDD8 && member_ref != 0 && (member_ref[-1] >= 0 || member_ref == D_L22_0021CC60[moby[0x21]])) {
        member = D_L22_001DFD9C + ((*(u16 *)member_ref & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        member_ref++;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x45C) = 1;
        }
    }
}
/* localdecomp:end func_L22_003B6C58 */
