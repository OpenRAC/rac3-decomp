#include "common.h"
#include "names/levels/level_02.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/moby/moby_group_flag_same_class.h"

/* localdecomp:start func_L02_003A5138 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

/* Walks the moby's group (byte +0x21, 0xFF for none) and, for each member of the same class,
   sets the word at pvars +0x2D8 to 1. */
void moby_group_flag_same_class(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        return;
    }
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2D8) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L02_003A5138 */
