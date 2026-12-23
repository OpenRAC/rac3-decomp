#include "common.h"

/* localdecomp:start func_L28_00391E48 */
__asm__(".extern D_L28_001DEC9C, 16");
extern u8 *D_L28_001DEC9C;
__asm__(".extern D_L28_001DECD8, 4");
extern s32 D_L28_001DECD8;
extern u16 *D_L28_0021B6A0[];

/* Walks the moby's group (index at +0x21) and sets the word at pvars +0x314 to 1 in every member
   of the same class; probably an alert passed round the group. */
void func_L28_00391E48(u8 *moby) {
    u16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = D_L28_0021B6A0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L28_001DECD8 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L28_0021B6A0[moby[0x21]])) {
        member = D_L28_001DEC9C + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x314) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L28_00391E48 */
