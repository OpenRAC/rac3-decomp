#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_003AF9E0 */
/* Clears the word at pvars +0x3D8. */
void func_L13_003AF9E0(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x3D8) = 0;
}
/* localdecomp:end func_L13_003AF9E0 */

/* localdecomp:start func_L13_003AF9F0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L13_001DF59C, 16");
extern s32 moby_group_last_index;
extern void alert_group_e81e0(s32 a, s32 b);

/* Alerts the moby's group: sets the alert word in the pvars of every member of its own class, of
   class 0x16BD and of class 0x1B39. */
void moby_l13_group_alert(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        return;
    }
    alert_group_e81e0(moby[0x21], 0);
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2F8) = 1;
        } else if (*(s16 *)(other + 0xAA) == 0x16BD) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2E8) = 1;
        } else if (*(s16 *)(other + 0xAA) == 0x1B39) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x3E4) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L13_003AF9F0 */
