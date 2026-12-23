#include "common.h"

/* localdecomp:start func_L02_0034FD58 */
extern u16 *D_L02_0021B460[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 D_L02_001DE9D8;

/* Walks the moby's group list and sets the word at pvars +0x2D8 to 1 on every member of the same
   class as the moby. */
void func_L02_0034FD58(u8 *moby) {
    u16 *entry;
    u8 *member;
    if (moby[0x21] == 0xFF)
        return;
    entry = D_L02_0021B460[moby[0x21]];
    /* An entry with the top bit set is the last one of the list. */
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L02_001DE9D8 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L02_0021B460[moby[0x21]])) {
        member = D_L02_001DE99C + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2D8) = 1;
        entry++;
    }
}
/* localdecomp:end func_L02_0034FD58 */

/* localdecomp:start func_L04_003CE6A8 */
extern s16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;

/* Walks the moby's group list and sets the word at pvars +0x2F8 to 1 on every member of the same
   class as the moby. */
void func_L04_003CE6A8(u8 *moby) {
    s16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = D_L04_0021C9A0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && entry != 0 && (entry[-1] >= 0 || entry == D_L04_0021C9A0[moby[0x21]])) {
        member = D_L04_001DFD9C + ((*(u16 *)entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        entry++;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2F8) = 1;
        }
    }
}
/* localdecomp:end func_L04_003CE6A8 */
