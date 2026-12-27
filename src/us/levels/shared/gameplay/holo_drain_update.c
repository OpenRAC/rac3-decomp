#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `holo_drain_update` in src/levels/shared/gameplay/points_extend_last.c.
 * Constants changed from PAL to NTSC-U: 150 -> 180; 0.04 -> 0.0333333; 0.02 -> 0.0166667; 37 ->
 * 45; 300 -> 360.
 */
#include "vu0.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0037BDC0 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern PlayerBoltsAndHealth player_bolts_us;
extern s32 D_L01_001D6694_0037BDC0;
/*
 * The Holo Shield's drain: while a living enemy is linked, hits each linked enemy for 1 when the
 * shared drain timer runs out, and while the hero is linked and within 5 u (25 squared), gives him
 * a point of health up to his maximum, which costs the shield a hit.
 */
void holo_drain_update_us(struct Moby *shield) {
    extern struct DamageRecord *moby_damage_record_us(struct Moby *);
    extern s32 timer_tick_us(s32 *);
    extern void damage_info_fill_unpushed(void *, struct Moby *, s32, f32);
    extern void damage_queue(struct Moby *, void *);
    extern void holo_link_draw(struct Moby *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 rand_below_us(s32);
    extern void rand_direction_us(void *, f32, f32);
    extern void particle_spawn_drift(void *, void *, u32, s32, s32, s32, s32, s32, f32);
    extern void hud_health_show_us(s32);
    HoloDrainDamage hit;
    HoloShieldVars *vars = shield->pvar;
    HoloDrainLink *link;
    HoloDrainLink *heal_link;
    struct HoloDrainRecord *at;
    Vec4f *position;
    struct Moby **linked;
    struct Moby *target;
    struct DamageRecord *health;
    s32 enemy_linked = 0;
    s32 i;
    link = vars->links;
    /* `at` steps through the pvars a link at a time, and the link's shield and moby are read at
       +0x130 and +0x134 from it (links[0]'s): retail addresses them from that cursor, not from
       the link. */
    at = (struct HoloDrainRecord *)vars;
    do {
        target = at->target;
        if (at->unk_130 != shield || target == 0) goto next_link;
        health = moby_damage_record_us(target);
        if (health == 0 || target == hero_us.body_moby ||
            target == 0 || target->pclass == 0 ||
            target->pclass->kind != 5 ||  /* the class's category, 5 an enemy */
            target->state == 0xFE || target->state == 0xFD || !(health->health > 0.0f) ||
            (target->mode_flags & 2) ||
            target->oclass == 0x1AE6 || target->oclass == 0x1A17 ||
            target->oclass == 0x1B27) goto next_link;
        enemy_linked = 1;
        if (D_L01_001D6694_0037BDC0 == 0 && timer_tick_us(&vars->drain_timer)) {
            damage_info_fill_unpushed(&hit, shield, 0x10000, 1.0f);
            hit.type = 0;
            hit.attacker_class = shield->oclass;
            hit.mode = enemy_linked;
            damage_queue(target, &hit);
            vars->drain_timer = 180;
        }
        holo_link_draw(shield, link);
next_link:
        at = (struct HoloDrainRecord *)((u8 *)at + sizeof(HoloDrainLink));
        link++;
    } while ((s32)at < (s32)((u8 *)vars + 12 * sizeof(HoloDrainLink)));
    i = 0;
    heal_link = vars->links;
    position = &vars->links[0].position;
    linked = &vars->links[0].moby;
    for (; i < 12; i++, heal_link++, position = (Vec4f *)((u8 *)position + sizeof(HoloDrainLink)),
                   linked = (struct Moby **)((u8 *)linked + sizeof(HoloDrainLink))) {
        s32 old, cap, value;
        if (*linked != hero_us.body_moby) continue;
        if (!enemy_linked) continue;
        if (!(vec_distance_squared(&hero_us.pos, position) < 25.0f)) continue;
        if (rand_below_us(2) == 0) {
            rand_direction_us(&hit.momentum, 0.0166666675f, 0.0333333351f);
            particle_spawn_drift(&hero_us.pickup_point, &hit.momentum, 0x50804040, 60,
                rand_below_us(255) & 255, 1, 64, 0, 0.4f);
            particle_spawn_drift(&hero_us.pickup_point, &hit.momentum, 0x407F7F7F, 60,
                rand_below_us(255) & 255, 1, 64, 0, 0.2f);
        }
        cap = player_bolts_us.max_health;
        if (!D_L01_001D6694_0037BDC0 && timer_tick_us(&vars->heal_timer)) {
            old = hero_us.health;
            if (old != 0) {
                value = old + vars->heal;
                if (value > cap) value = cap;
                hero_us.health = value;
                if (old != value) {
                    vars->heal_timer = 45;
                    vars->hits -= (u16)vars->heal;
                    if (vars->hits < 0) vars->hits = 0;
                    hud_health_show_us(360);
                }
            }
        }
        holo_link_draw(shield, heal_link);
        break;
    }
}
/* localdecomp:end func_L01_0037BDC0 */
