#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B52E8 */
extern s32 rand_below_us(s32);
extern void jumping_boss_set_state_us(struct Moby *, s32);
extern s32 sound_stream_queue_add(s32, struct Moby *, s32, s32);
extern void moby_set_triggered(struct Moby *, s32);

/* Switches the moby's mode (stored at offset 0x31F) to a1, resetting its counter when it changes.
 * Then sets state 6 or 7 for mode 0, or plays a sound and sets state 0xB or 0xC for mode 1, picking
 * randomly when unchanged. */
void jumping_boss_start_attack_us(struct Moby *a0, s32 a1) {
    struct JumpingBossVars *s = a0->pvar;
    s32 old = s->attack_set;
    s32 changed = old != a1;

    if (changed) {
        s->health = s->damage.health;
        s->attack_set = a1;
        s->counter = 0;
    }
    if (a1 == 0) {
        if (changed || rand_below_us(4) == 0) {
            jumping_boss_set_state_us(a0, 6);
        } else {
            jumping_boss_set_state_us(a0, 7);
        }
    } else if (a1 == 1) {
        if (s->timer_328 == 0) {
            sound_stream_queue_add(4, a0, 0, 0x78);
            s->timer_328 = 0x258;
        }
        if (changed || rand_below_us(4) == 0) {
            jumping_boss_set_state_us(a0, 0xB);
        } else {
            jumping_boss_set_state_us(a0, 0xC);
        }
    }
    moby_set_triggered(a0, 0);
}
/* localdecomp:end func_L07_003B52E8 */
