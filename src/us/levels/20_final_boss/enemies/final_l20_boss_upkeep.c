#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L20_003D4708 */

extern s32 final_boss_init_us(void *);
extern s32 item_machine_request_item(void *, s32);
extern void final_boss_place_arms(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void enemy_group_alert_same_class(void *);
extern void func_003BF4F8(void *, void *);
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern struct Hero hero_us;
extern u8 *moby_list_head_final_boss_us;
__asm__(".extern D_L20_001E02A8, 16");
extern s32 final_boss_death_count_snapshot_us;
__asm__(".extern D_L20_001E2698, 16");
extern s32 final_boss_hero_death_count_us;
__asm__(".extern D_L20_001D67A8, 16");
extern s32 final_boss_phase_two_started_us;
extern u8 D_L20_001DEBF0_003D4708;
extern u8 D_L20_001DEBF4_003D4708;
extern u8 final_boss_trail_axis_length;

/* Per-frame update of an enemy with a health counter: advances its phase thresholds, handles hits
 * with `enemy_take_hit_us` (probably enemy_take_hit) and a sound, flips to an anim and state when the
 * hero is dead, and updates its enemy roster entry and a bar; returns 0. */
s32 final_l20_boss_upkeep_us(struct Moby *obj) {
    struct FinalBossVars *p = obj->pvar;
    struct Moby *o;
    s32 saved;

    if (obj->state == 0) {
        if (final_boss_init_us(obj) != 0) {
            return 1;
        }
    }
    if (700.0f <= fabs_asm(p->damage.health - (f32)p->last_health)) {
        for (o = moby_list_head_final_boss_us; o != 0; o = o->next) {
            if (o->oclass == 0x1941) {
                item_machine_request_item(o, 0);
            }
        }
        p->last_health = (s32)p->damage.health;
    }
    if (p->damage.health < (f32)p->phase2_health) {
        if (p->phase < 2) {
            final_boss_phase_two_started_us = 1;
            p->unk_638 = 1;
            p->phase = 2;
        }
    }
    if (p->damage.health < (f32)p->phase3_health) {
        if (p->phase != 3) {
            p->phase = 3;
        }
    }
    if (p->damage.health < (f32)p->phase4_health) {
        if (p->phase != 4) {
            p->phase = 4;
        }
    }
    final_boss_place_arms(obj);
    saved = (s32)p->damage.health;
    if (enemy_take_hit_us(obj, &p->reaction, 0, 0, 0) != 0) {
        if (p->unk_664 == 0) {
            p->unk_664 = 0x78;
            moby_play_sound_us(7, 0, obj);
        }
        enemy_group_alert_same_class(obj);
    }
    if (p->damage.health < (f32)saved) {
        p->reaction.pulse.to[0] = D_L20_001DEBF0_003D4708;
        p->reaction.pulse.to[1] = D_L20_001DEBF4_003D4708;
        p->reaction.pulse.to[2] = final_boss_trail_axis_length;
        func_003BF4F8(obj, &p->reaction);
    }
    if (final_boss_death_count_snapshot_us == final_boss_hero_death_count_us && hero_us.health <= 0) {
        final_boss_hero_death_count_us = final_boss_death_count_snapshot_us + 1;
    }
    if (hero_us.health <= 0) {
        if (obj->behavior != 4 && obj->state != 5 && obj->state != 6) {
            if (rand_below_us(2) != 0) {
                if (obj->cur_seq != 3) {
                    moby_anim_blend_us(obj, 3, 0, 7);
                }
            } else {
                if (obj->cur_seq != 4) {
                    moby_anim_blend_us(obj, 4, 0, 7);
                }
            }
            moby_set_state(obj, 0x1F, 4);
        }
    }
    if (p->damage.infected != 0) {
        enemy_roster_add(obj, 5);
        if (obj->behavior == 0) {
            enemy_find_target(obj, p->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(obj, p->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(obj, 3);
        if (obj->behavior == 0) {
            enemy_find_target(obj, p->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(obj, p->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2CC, 10.0f, 1.0f);
        }
    }
    hud_l01_health_gauge_show(5, 0, p->damage.health / (f32)p->damage.max_health);
    return 0;
}
/* localdecomp:end func_L20_003D4708 */
