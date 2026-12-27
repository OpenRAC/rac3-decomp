#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00447718 */
#include "vu0.h"
#include "structs/moby.h"
/*
 * Deals a blast's damage to the mobys in a list, each pushed out from the blast by `push_out` and
 * up by `push_up` (open-rac-engine docs/research/weapons.md: the RY3NO V1 blast 4 out and 6 up,
 * the explosive crate's 1 and 1 on the hero).
 */
void blast_damage_apply(struct Moby *attacker, Vec4f *position, struct Moby **targets, s32 count, struct Moby *ignore, s32 flags, s32 type, s32 mode, s32 extra, f32 damage, f32 push_out, f32 push_up)
{
    extern f32 fast_atan2(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void damage_queue(struct Moby *, HoloDrainDamage *);
    vu0_v4 centre;
    HoloDrainDamage hit;
    f32 angle;
    vu0_v4 *c = &centre;
    *(vu0_q *)&centre = *(vu0_q *)position;
    if (count > 0) {
    struct Moby **target = targets;
    s32 left = count;
    do {
        if (*target != ignore) {
            hit.attacker = attacker;
            hit.attacker_class = attacker->oclass;
            hit.flags = flags;
            hit.damage = damage;
            hit.pushed = flags;
            hit.type = type;
            hit.mode = mode;
            hit.extra = extra;
            angle = fast_atan2((*target)->position.x - c->x, (*target)->position.y - c->y);
            hit.momentum.x = fast_cos(angle) * push_out;
            hit.momentum.y = fast_sin(angle) * push_out;
            hit.momentum.z = push_up;
            hit.momentum.w = 5627.9248046875f;
            damage_queue(*target, &hit);
        }
        left--;
        target++;
    } while (left != 0);
    }
}
/* localdecomp:end func_L01_00447718 */
