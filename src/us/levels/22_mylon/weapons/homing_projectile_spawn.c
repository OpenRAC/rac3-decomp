#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "pvars/mylon.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/mylon_records.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `homing_projectile_spawn` in
 * src/levels/22_mylon/weapons/projectile_l22_impact_burst.c. Constants changed from PAL to NTSC-U:
 * 75 -> 90.
 */
/* localdecomp:start func_L22_00343770 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, s32);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 vec_length_xy_us(f32 *);
extern struct DamageRecord *moby_damage_record_us(s32);
extern f32 homing_projectile_full_scale_us;
__asm__(".extern D_L22_001DD0FC, 4");

/* Spawns a moby of class 0xA72 attached to a parent with moby_follow_parent, sets its position, yaw
 * and pitch from a direction vector, stores its parameters and scale in its vars; returns it or 0. */
struct Moby *homing_projectile_spawn_us(s32 a0, vu0_q *a1, f32 *a2, s32 a3, s32 a4, s32 a5, f32 fa, f32 fb) {
    struct Moby *o = moby_spawn_us(0xA72, 0x80);
    struct HomingProjectileVars *st;
    struct DamageRecord *q;
    if (o != 0) {
        st = o->pvar;
        moby_follow_parent(o, a0);
        *(vu0_q *)&o->position = *a1;
        o->rotation.z = vec3_scale_in_place_us(a2[0], a2[1]);
        o->rotation.y = -vec3_scale_in_place_us(vec_length_xy_us(a2), a2[2]);
        *(vu0_q *)&st->unk_00 = *(vu0_q *)a2;
        st->timer = 0x5A;
        st->owner = a0;
        st->damage = a3;
        st->color = a4;
        st->turn_rate = fb;
        st->trail_length = 0;
        st->particle_scale = fa;
        if (a5 != 0) {
            q = moby_damage_record_us(a5);
            if (q != 0) {
                q->target_flags = q->target_flags | 0x80;
                if (q->no_homing != 0) {
                    st->target = 0;
                } else {
                    *(s32 *)&st->target = a5;
                }
            } else {
                *(s32 *)&st->target = a5;
            }
        }
        if (fa == 1.0f) {
            o->scale = o->pclass->scale * homing_projectile_full_scale_us;
        } else {
            o->scale = o->pclass->scale * fa;
        }
    }
    return o;
}
/* localdecomp:end func_L22_00343770 */
