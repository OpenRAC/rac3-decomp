#include "common.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"

/* localdecomp:start func_L27_0039EF90 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L27_001DED1C, 16");
extern s32 moby_group_count_aquatos;

/* Sets the flag at pvars+0x45C of every moby of the same class in this moby's group (probably an
   alert passed to the whole group). */
void alert_group_members(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF)
        return;
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_count_aquatos && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(other + 0x68) + 0x45C) = 1;
        member++;
    }
}
/* localdecomp:end func_L27_0039EF90 */
