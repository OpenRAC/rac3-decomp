#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00561248 */
/* from `homing_projectile_spawn` (rac3, level 22), the same object spawner */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern struct DamageRecord *moby_damage_record_us(s32);

/* Spawns a moby (class 0x1B1E) following parent a0 at position a1 with the direction a2 normalised
 * into its matrix, storing the extra parameters in its vars and optionally linking a damage record
 * for a5. Returns the moby. */
struct Moby *node_turret_missile_spawn_us(s32 a0, vu0_q *a1, vu0_q *a2, s32 a3, s32 a4, f32 fa, s32 a5, f32 fb, s32 a6, f32 fc) {
    struct Moby *o = moby_spawn_us(0x1B1E, 0x80);
    struct NodeTurretMissileVars *st;
    struct DamageRecord *q;
    vu0_q tmp;
    vu0_q value;
    u8 *c0;
    u8 *d0;
    u8 *e0;
    if (o != 0) {
        st = o->pvar;
        moby_follow_parent(o, a0);
        c0 = o->matrix;
        d0 = &o->matrix[1];
        e0 = &o->matrix[2];
        *(vu0_q *)&o->position = *a1;
        tmp = *a2;
        vec_set_length_us(&tmp, &tmp, 1.0f);
        *(vu0_q *)c0 = tmp;
        vec3_cross_us(d0, c0, e0);
        vec3_cross_us(e0, d0, c0);
        value = *a2;
        st->unk_10 = a6;
        *(vu0_q *)&st->unk_00 = value;
        st->owner = a0;
        st->damage = a3;
        st->unk_1C = a4;
        st->trail_scale = fa;
        st->turn_limit = fb;
        st->blast_radius = fc;
        st->unk_12 = 0;
        if (a5 != 0) {
            q = moby_damage_record_us(a5);
            o->mode_flags = o->mode_flags | 0x100;
            if (q != 0) {
                q->target_flags = q->target_flags | 0x80;
                if (q->no_homing != 0) {
                    st->target = 0;
                } else {
                    st->target = a5;
                }
            }
        }
        o->scale = o->pclass->scale * 0.5f;
    }
    return o;
}
/* localdecomp:end func_L39_00561248 */
