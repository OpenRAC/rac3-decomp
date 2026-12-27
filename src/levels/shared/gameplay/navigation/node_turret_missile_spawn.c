#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00561D28 */
/* from `homing_projectile_spawn` (rac3, level 22), the same object spawner */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern struct DamageRecord *moby_damage_record(s32);
/* Spawns a homing projectile (class 0x1B1E) at pos with velocity vel and returns it. The
   lifetime is given in 60 Hz frames; a target moby with no special flag is remembered for
   homing. */
struct Moby *node_turret_missile_spawn(s32 owner, vu0_q *pos, vu0_q *vel, s32 damage, s32 a4, f32 trail_scale, s32 target, f32 turn_limit, s32 lifetime, f32 blast_radius) {
    struct Moby *moby = moby_spawn(0x1B1E, 0x80);
    struct NodeTurretMissileVars *pvars;
    struct DamageRecord *target_record;
    vu0_q tmp;
    u8 *c0;
    u8 *d0;
    u8 *e0;
    if (moby != 0) {
        pvars = moby->pvar;
        moby_follow_parent(moby, owner);
        c0 = moby->matrix;
        d0 = &moby->matrix[1];
        e0 = &moby->matrix[2];
        *(vu0_q *)&moby->position = *pos;
        tmp = *vel;
        vec_set_length(&tmp, &tmp, 1.0f);
        *(vu0_q *)c0 = tmp;
        vec3_cross(d0, c0, e0);
        vec3_cross(e0, d0, c0);
        *(vu0_q *)&pvars->unk_00 = *vel;
        pvars->owner = owner;
        pvars->damage = damage;
        pvars->unk_1C = a4;
        pvars->trail_scale = trail_scale;
        pvars->turn_limit = turn_limit;
        pvars->blast_radius = blast_radius;
        pvars->unk_12 = 0;
        pvars->unk_10 = (lifetime * 5 + 2) / 6;
        if (target != 0) {
            target_record = moby_damage_record(target);
            moby->mode_flags = moby->mode_flags | 0x100;
            if (target_record != 0) {
                target_record->target_flags = target_record->target_flags | 0x80;
                if (target_record->no_homing != 0) {
                    pvars->target = 0;
                } else {
                    pvars->target = target;
                }
            }
        }
        moby->scale = moby->pclass->scale * 0.5f;
    }
    return moby;
}
/* localdecomp:end func_L39_00561D28 */
