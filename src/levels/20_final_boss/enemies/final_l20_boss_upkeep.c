#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_l20_boss_upkeep.h"
#include "pvars/final_boss.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L20_003D61B8 */
#include "vu0.h"


extern s32 final_boss_init(void *);
extern s32 item_machine_request_item(void *, s32);
extern void final_boss_place_arms(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void enemy_group_alert_same_class(void *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern struct Hero hero;
extern u8 *moby_list_head;
__asm__(".extern D_L20_001E02A8, 16");
extern s32 final_boss_death_count_snapshot;
__asm__(".extern D_L20_001E2698, 16");
extern s32 final_boss_hero_death_count;
__asm__(".extern D_L20_001D67A8, 16");
extern s32 final_boss_phase_two_started;
extern u8 D_L20_001DEBB0;
extern u8 D_L20_001DEBB4;
extern u8 D_L20_001DEBB8;

/* Per-frame upkeep for the final boss; returns 1 if setup asked for it to be removed. Advances
   the fight phase as health drops, handles damage and its reaction, counts a hero death, picks a
   flinch or idle animation, seeks a target and updates the health bar. */
s32 final_l20_boss_upkeep(struct Moby *moby) {
    struct FinalBossVars *pvars = moby->pvar;
    struct Moby *other;
    s32 health_before_hit;

    if (moby->state == 0) {
        if (final_boss_init(moby) != 0) {
            return 1;
        }
    }
    if (700.0f <= fabs_asm(pvars->damage.health - (f32)pvars->last_health)) {
        for (other = moby_list_head; other != 0; other = other->next) {
            if (other->oclass == 0x1941) {
                item_machine_request_item(other, 0);
            }
        }
        pvars->last_health = (s32)pvars->damage.health;
    }
    if (pvars->damage.health < (f32)pvars->phase2_health) {
        if (pvars->phase < 2) {
            final_boss_phase_two_started = 1;
            pvars->unk_638 = 1;
            pvars->phase = 2;
        }
    }
    if (pvars->damage.health < (f32)pvars->phase3_health) {
        if (pvars->phase != 3) {
            pvars->phase = 3;
        }
    }
    if (pvars->damage.health < (f32)pvars->phase4_health) {
        if (pvars->phase != 4) {
            pvars->phase = 4;
        }
    }
    final_boss_place_arms(moby);
    health_before_hit = (s32)pvars->damage.health;
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        if (pvars->unk_664 == 0) {
            pvars->unk_664 = 100;
            moby_play_sound(7, 0, moby);
        }
        enemy_group_alert_same_class(moby);
    }
    if (pvars->damage.health < (f32)health_before_hit) {
        pvars->reaction.pulse.to[0] = D_L20_001DEBB0;
        pvars->reaction.pulse.to[1] = D_L20_001DEBB4;
        pvars->reaction.pulse.to[2] = D_L20_001DEBB8;
        moby_hit_flash_start_front(moby, &pvars->reaction);
    }
    if (final_boss_death_count_snapshot == final_boss_hero_death_count && hero.health <= 0) {
        final_boss_hero_death_count = final_boss_death_count_snapshot + 1;
    }
    if (hero.health <= 0) {
        if (moby->behavior != 4 && moby->state != 5 && moby->state != 6) {
            if (rand_below(2) != 0) {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 6);
                }
            } else {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 6);
                }
            }
            moby_set_state(moby, 0x1F, 4);
        }
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    hud_l01_health_gauge_show(5, 0, pvars->damage.health / (f32)pvars->damage.max_health);
    return 0;
}
/* localdecomp:end func_L20_003D61B8 */
