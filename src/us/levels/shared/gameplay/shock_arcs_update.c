#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"
/* localdecomp:start func_L01_0034C870 */
#include "vu0.h"
extern struct ShockArcs shock_arcs_us[];


/* Per-frame update of the arcs that belong to owner: places each end on its moby, advances the
   wobble (100 times faster while the arc is still reaching), extends the tip toward the target
   and, on arrival, queues the damage hit and throws sparks. An arc is freed once its linger time
   ends. */
void shock_arcs_update_us(struct SoldierLink *owner) {
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern void gravity_direction_us(void *, f32 *, s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 timer_tick_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void shock_arc_sparks_us(void *, s32, s32);
    vu0_v4 delta;
    vu0_q damage[3];
    vu0_v4 first, second, temporary;
    s32 i;
    for (i = 0; i < 48; i++) {
        struct ShockArcsArc *p = &shock_arcs_us[i];
        struct DamageRecord *info;
        if (p->unk_AC != owner) continue;
        p->unk_20 = p->unk_40;
        if (p->moby2) {
            info = moby_damage_record_us(p->moby2);
            if (info) {
                gravity_direction_us(&((struct Moby *) p->moby2)->position, (f32 *)&delta, 1);
                vec_scale_us((f32 *)&delta, (f32 *)&delta, info->aim_height);
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(first), "=m"(p->unk_20)
                    : "m"(p->unk_20), "m"(*(vu0_v4 *)&*(vu0_q *)&((struct Moby *)p->moby2)->position), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)&p->unk_20 = *(vu0_q *)&((struct Moby *)p->moby2)->position;
            }
        }
        if (p->timer) {
            p->first_angle_x = angle_add_us(p->first_angle_x, p->first_rate_x * 100.0f);
            p->first_angle_y = angle_add_us(p->first_angle_y, p->first_rate_y * 100.0f);
            p->first_angle_z = angle_add_us(p->first_angle_z, p->first_rate_z * 100.0f);
            p->second_angle_x = angle_add_us(p->second_angle_x, p->second_rate_x * 100.0f);
            p->second_angle_y = angle_add_us(p->second_angle_y, p->second_rate_y * 100.0f);
            p->second_angle_z = angle_add_us(p->second_angle_z, p->second_rate_z * 100.0f);
        } else {
            p->first_angle_x = angle_add_us(p->first_angle_x, p->first_rate_x);
            p->first_angle_y = angle_add_us(p->first_angle_y, p->first_rate_y);
            p->first_angle_z = angle_add_us(p->first_angle_z, p->first_rate_z);
            p->second_angle_x = angle_add_us(p->second_angle_x, p->second_rate_x);
            p->second_angle_y = angle_add_us(p->second_angle_y, p->second_rate_y);
            p->second_angle_z = angle_add_us(p->second_angle_z, p->second_rate_z);
        }
        p->unk_00 = fast_cos_us(p->first_angle_x) * p->unk_78;
        p->unk_04 = fast_sin_us(p->first_angle_y) * p->unk_7C;
        p->unk_08 = -fast_sin_us(p->first_angle_z) * p->unk_80;
        p->unk_10 = fast_cos_us(p->second_angle_x) * p->unk_9C;
        p->unk_14 = fast_sin_us(p->second_angle_y) * p->unk_A0;
        p->unk_18 = -fast_sin_us(p->second_angle_z) * p->unk_A4;
        p->unk_30 = p->unk_50;
        if (p->moby) {
            info = moby_damage_record_us(p->moby);
            if (info) {
                gravity_direction_us(&((struct Moby *) p->moby)->position, (f32 *)&delta, 1);
                vec_scale_us((f32 *)&delta, (f32 *)&delta, info->aim_height);
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(second), "=m"(p->unk_30)
                    : "m"(p->unk_30), "m"(((struct ShockArcsRecord *)p->moby)->unk_10), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)&p->unk_30 = *(vu0_q *)&((struct Moby *)p->moby)->position;
            }
        }
        vec3_lerp_us(&p->unk_30, &p->unk_20, &p->unk_30, 1.0f - (f32)p->timer / (f32)p->unk_BC);
        if (timer_tick_us(&p->timer)) {
            if (((struct ShockArcsRecord *)p->moby)->unk_98 && !p->unk_C0 && p->unk_C4) {
                vec_sub_ab(&delta, &p->unk_30, &p->unk_20);
                vec_set_length_us(&delta, &delta, 0.0333333351f);
                {
                    f32 dmg = p->unk_C8;
                    owner->next = ((ShockArcsArcUnkCC *)p->unk_CC)->unk_20;
                    damage_info_fill(damage, owner, 0x410000, dmg, &delta);
                }
                ((struct FireballDamage *) damage)->unk_18[0] = 5;
                ((struct FireballDamage *) damage)->unk_18[1] = 3;
                ((struct FireballDamage *)damage)->oclass = owner->class_id;
                damage_queue(p->moby, damage);
                p->unk_C0 = 1;
                shock_arc_sparks_us(&p->unk_30, 10, 1);
            }
            if (timer_tick_us(&p->unk_A8[0])) p->unk_AC = 0;
        }
    }
}
/* localdecomp:end func_L01_0034C870 */
