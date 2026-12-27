#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"

/*
 * NTSC-U version of `wheeled_boss_sweep_arms` in
 * src/levels/07_annihilation_nation/weapons/turret_aim_at_target.c. Constants changed from PAL to
 * NTSC-U: 0.009 -> 0.0075.
 */
#include "structs/moby.h"
#include "vu0.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "vu0.h"
extern void wheeled_boss_sweep_arms_us(struct Moby *);
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L07_003B2388 */
void wheeled_boss_sweep_arms_us(struct Moby *self) {
    extern f32 cosine_ease_us(f32, f32, f32);
    extern void wheeled_boss_pose_arm(void *, s32, f32);
    struct WheeledBossVars *p = self->pvar;
    f32 v;
    f32 r;
    s32 i;
    f32 a;

    a = 1.5f;
    v = p->phase + 0.00749999983f;
    p->phase = v;
    if (v > a) {
        v -= a;
        p->phase = v;
    }

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            a = p->phase;
            if (a < 1.0f) {
                v = a;
            } else {
                v = (1.5f - a) * 2.0f;
            }
        } else {
            f32 b;

            /* the group's loop notes make flow count this read of p at loop depth 2 (9 refs),
               so global alloc gives p $s0 before i, as retail; rac2 precedent for the same effect:
               src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
            do { b = p->phase; } while (0);
            if (b < 0.5f) {
                v = b * 2.0f;
            } else {
                v = 1.5f - b;
            }
        }
        v = cosine_ease_us(-7.0f, 7.0f, v);
        if (i == 0) {
            r = v + -2.0f;
        } else {
            r = v + 2.0f;
        }
        wheeled_boss_pose_arm(self, i, r);
    }
}
/* localdecomp:end func_L07_003B2388 */
