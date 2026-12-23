#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003C6920 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 moby_group_total;

/* Alerts every moby of the same class in this moby's group by setting the word at pvars +0x2F8. */
void machine_gun_enemy_alert_group(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2F8) = 1;
        }
    }
}
/* localdecomp:end func_L05_003C6920 */
