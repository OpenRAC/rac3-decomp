#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 rand_below_us(s32);
extern void moby_point_position_us(struct Moby *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L19_003B0198 */
extern u8 D_L19_001E2100_003B0198[];
extern s32 D_L19_001DF758_003B0198;
extern s32 D_L19_0021C260_003B0198[];
extern s32 soldier_init_us(struct Moby *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern void soldier_voice_line_us(struct Moby *obj, s32 mode);
extern void moby_set_triggered(void *, s32);
extern void moby_group_set_triggered(s32, s32);
extern s32 soldier_break_parts_by_health(struct Moby *self, f32 a, f32 b, f32 c);
extern s32 soldier_wreck(struct Moby *obj);
extern void moby_remove_us(void *);
extern void moby_killed_us(struct Moby *, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update for an enemy moby: sets damage scale, reacts to health changes with sounds and
 * hit effects, removes itself and its child on death (moby_killed), and otherwise adds to the enemy
 * roster and finds a target. Returns 1 if it was removed or handled early. */
s32 soldier_damage_update_us(struct Moby *obj) {
    struct SoldierVars *v = obj->pvar;
    vu0_v4 p;
    f32 hp;
    s32 n;
    s32 a;
    s32 k;

    if (obj->state == 0 && soldier_init_us(obj) != 0)
        return 1;
    if (obj->behavior == 5)
        v->damage.aim_height = 0.5f;
    else if (obj->prev_seq == 6)
        v->damage.aim_height = 0.75f;
    else
        v->damage.aim_height = 2.0f;
    hp = v->damage.health;
    if (obj->in_view != 0 && vec_distance_squared(D_L19_001E2100_003B0198, &obj->position) < 576.0f) {
        moby_ground_probe(obj);
        obj->shadow_range = 0x16;
    }
    n = enemy_take_hit_us(obj, &v->reaction, 0, 0, 0);
    if (hp != v->damage.health) {
        if (0.0f < v->damage.health) {
            if (v->unk_3B2 == 0) {
                moby_play_sound_us(5, 0, obj);
                v->unk_3B2 = v->timer_3B0;
            }
            if ((u32)n >= 2)
                soldier_voice_line_us(obj, 0);
        }
        moby_set_triggered(obj, 1);
        k = obj->group;
        if (k < D_L19_001DF758_003B0198 && D_L19_0021C260_003B0198[k] != 0)
            moby_group_set_triggered(k, 1);
        soldier_break_parts_by_health(obj, hp, v->damage.health, v->damage.max_health);
        if (v->damage.health <= 0.0f && obj->behavior != 5 && rand_below_us(100) <= v->unk_3A4)
            soldier_wreck(obj);
    }
    if (v->damage.sucked_in != 0 || v->damage.swallowed != 0 || v->damage.life_state == 2) {
        moby_remove_us(v->child);
        moby_killed_us(obj, 0, 3);
        moby_remove_us(obj);
        return 1;
    }
    enemy_infection_update_us(obj, &v->damage, 0);
    if (v->damage.infected != 0) {
        a = 5;
        n = 3;
    } else {
        a = 3;
        n = 1;
    }
    if (((*(unsigned long *)&obj->update_dist & 0x104100000000L) != 0x4100000000L || obj->collision != 0)
        && 0.0f < v->damage.health)
        enemy_roster_add(obj, a);
    moby_point_position_us(obj, 4, (u8 *)&p);
    if (obj->behavior == 0)
        enemy_find_target(obj, v->zone_350, &p, 0, 0, 0, n, 0, 0, 0, v->scale_354, 10.0f, 1.0f);
    else
        enemy_find_target(obj, v->zone_358, &p, 0, 0, 0, n, 0, 0, 0, v->scale_35C, 10.0f, 1.0f);
    return 0;
}
/* localdecomp:end func_L19_003B0198 */
