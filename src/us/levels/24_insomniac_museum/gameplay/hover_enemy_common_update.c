#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hover_enemy_common_update` in
 * src/levels/24_insomniac_museum/gameplay/museum_exhibit_update.c. Constants changed from PAL to
 * NTSC-U: 12 -> 15.
 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L24_00358F08 */
extern u8 D_L24_001E2200_00358F08[];
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void hover_enemy_init_us(void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void hover_enemy_end_charge(void *, s32);
extern void moby_killed_us(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void hover_enemy_alert_group(struct Moby *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern f32 hover_enemy_search_radius(void *);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Updates an enemy moby: wakes when the hero is near, handles falling damage, hit reaction (state
 * 0xC, anim 4) and death via moby_killed, takes hits with `enemy_take_hit_us` (probably
 * enemy_take_hit), and registers itself with the enemy roster and target finder. */
void hover_enemy_common_update_us(struct Moby *a0) {
    struct HoverEnemyVars *p = a0->pvar;
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L24_001E2200_00358F08, &a0->position) < 576.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x16;
        }
    }
    if (a0->behavior == 0 && a0->state == 0) {
        hover_enemy_init_us(a0);
    }
    if (a0->position.z <= p->reaction.minimum_height) {
        damage_queue_add_unpushed(a0, a0, 0x10000, &a0->position, (f32)p->damage.max_health);
    }
    if (a0->class_byte != 0 && a0->behavior != 5 && 0.0f < p->damage.health) {
        hover_enemy_end_charge(a0, 0);
        moby_set_state(a0, 0xC, 5);
        if (a0->cur_seq != 4) {
            moby_anim_blend_us(a0, 4, 0, 0xF);
        }
        a0->anim_speed = 0.75f;
    }
    if (p->damage.swallowed != 0) {
        moby_killed_us(a0, 0, 3);
        moby_remove_us(a0);
        return;
    }
    if (enemy_take_hit_us(a0, &p->reaction.pulse.timer, 0, 0, 0) != 0) {
        hover_enemy_alert_group(a0);
        hover_enemy_end_charge(a0, 1);
    }
    enemy_infection_update_us(a0, &p->damage, 0);
    if (p->damage.infected != 0) {
        enemy_roster_add(a0, 5);
        enemy_find_target(a0, p->zone, 0, 0, 0, 0, 3, 0, 0, 0, hover_enemy_search_radius(a0), 10.0f, 1.0f);
    } else {
        enemy_roster_add(a0, 3);
        enemy_find_target(a0, p->zone, 0, 0, 0, 0, 1, 0, 0, 0, hover_enemy_search_radius(a0), 10.0f, 1.0f);
    }
}
/* localdecomp:end func_L24_00358F08 */
