#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"

#include "structs/moby.h"
#include "vu0.h"
extern s32 moby_is_triggered(void *);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);

/* localdecomp:start func_L07_003B53E8 */
extern u8 *D_L07_001DF41C_003B53E8;

/* In the first stage, returns 1 when the boss should break off: after four attacks, when
   triggered, or (unless ignore_damage) after losing more than 10 percent health since the set
   began. */
s32 jumping_boss_should_switch_us(struct Moby *moby, u8 arg1) {
    struct JumpingBossVars *s = moby->pvar;
    u8 *p;
    f32 d;

    if (s->phase != 0) {
        return 0;
    }
    if (s->counter >= 4) {
        return 1;
    }
    if (moby_is_triggered(moby) != 0) {
        if (s->unk_32A == 0) {
            p = D_L07_001DF41C_003B53E8 + (s->child_index << 8);
            if (p[0xBC] == 0) {
                p[0xBC] = 1;
            }
            sound_stream_queue_add(0xC, (s32)p, 0, 0x78);
            s->unk_32A = 0x4B0;
        }
        return 1;
    }
    if (arg1 != 0) {
        return 0;
    }
    d = s->health - s->damage.health;
    if ((f32)s->damage.max_health * 0.1f < d) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003B53E8 */
