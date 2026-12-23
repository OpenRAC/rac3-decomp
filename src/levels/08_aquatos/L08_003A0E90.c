#include "common.h"

/* localdecomp:start func_L08_003A0E90 */
extern s16 *D_L08_0021BEA0[];
extern u8 *D_L08_001DF21C;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 D_L08_001DF258;

/* Alerts the moby's group: sets the flag at pvars +0x198 on every member of the same class. */
void func_L08_003A0E90(u8 *moby) {
    s16 *member;
    u8 *other;

    if (moby[0x21] == 0xFF) {
        return;
    }
    member = D_L08_0021BEA0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L08_001DF258 && member != 0 && (member[-1] >= 0 || member == D_L08_0021BEA0[moby[0x21]])) {
        other = D_L08_001DF21C + ((*(u16 *)member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x198) = 1;
        }
    }
}
/* localdecomp:end func_L08_003A0E90 */
