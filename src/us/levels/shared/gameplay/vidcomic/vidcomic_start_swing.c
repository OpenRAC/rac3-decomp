#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L30_004E2F50 */
extern u8 hero_us[];
extern void func_L30_004DC648(s32, s32, f32);
extern void hero_change_state_vidcomic_us(s32, s32);

/* Calls func_L30_004DC648 with state 0x3A and a count and amount depending on the target's
 * animation (0xE and 2, or 0xB and 5), sets some hero fields, and calls `hero_change_state_vidcomic_us` with 0x9C
 * unless a pending value is 2. */
void vidcomic_start_swing(void) {
    u8 *global = hero_us;
    u8 *part = *(u8 **)(global + 0x25C0);
    s32 count = 0xE;
    s32 amount = 2;
    s32 pending;
    if (part[0x43] == 0x3A) {
        count = 0xB;
        amount = 5;
    }
    func_L30_004DC648(0x3A, count, (f32)amount);
    pending = *(s32 *)(global + 0x25CC);
    *(s16 *)(global + 0x1B3C) = 1;
    *(s16 *)(global + 0xBDC) = 0;
    if (pending != 2) {
        hero_change_state_vidcomic_us(0x9C, 0);
    }
    *(s16 *)(global + 0x1E0) = 0x14;
}
/* localdecomp:end func_L30_004E2F50 */
