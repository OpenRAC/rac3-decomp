#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_004E2F50 */
extern struct Hero hero_us;
extern void func_L30_004DC648(s32, s32, f32);
extern void hero_change_state_vidcomic_us(s32, s32);

/* Calls func_L30_004DC648 with state 0x3A and a count and amount depending on the target's
 * animation (0xE and 2, or 0xB and 5), sets some hero fields, and calls `hero_change_state_vidcomic_us` with 0x9C
 * unless a pending value is 2. */
void vidcomic_start_swing_us(void) {
    struct Hero *global = &hero_us;
    struct BodyRecord *part = (struct BodyRecord *)global->body_moby;
    s32 count = 0xE;
    s32 amount = 2;
    s32 pending;
    if (part->cur_seq == 0x3A) {
        count = 0xB;
        amount = 5;
    }
    func_L30_004DC648(0x3A, count, (f32)amount);
    pending = global->state_type;
    global->unk_1B3C = 1;
    global->attack_record = 0;
    if (pending != 2) {
        hero_change_state_vidcomic_us(0x9C, 0);
    }
    global->land_lockout = 0x14;
}
/* localdecomp:end func_L30_004E2F50 */
