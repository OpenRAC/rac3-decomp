#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;

/* localdecomp:start func_L01_004DC1C0 */
extern s16 armor_worn_us[]; /* the armor worn, 0-4 */
extern s32 level_current_us; /* the level */
extern u8 progress_flags_us[][16]; /* each level's areas' flags: 0x80 no help */
extern s32 area_deaths_us[][16]; /* each level's areas' deaths */
extern f32 hero_armor_damage_factor(s32 armor); /* the armor's damage factor */
extern s32 help_measure(s32 level, s32 area);
extern void hud_health_show_us(s32 frames);

/*
 * Health -= damage x the armor's factor x the help measure's, rounded, at least 1; never below 0.
 */
void hero_damage_us(s32 damage) {
    s32 armor;
    f32 factor;
    s32 deaths;

    if (damage == 0) {
        return;
    }
    armor = armor_worn_us[0];
    if (armor >= 5) {
        armor = 4;
    }
    if (armor < 0) {
        armor = 0;
    }
    factor = hero_armor_damage_factor(armor);
    /* where he keeps dying: less over a measure of 250 and 6 deaths */
    if (hero_us.body_kind == 0 &&
        !(progress_flags_us[level_current_us][hero_us.area & 0xF] & 0x80)) {
        deaths = area_deaths_us[level_current_us][hero_us.area & 0xF];
        if (help_measure(level_current_us, hero_us.area) > 250 && deaths > 6) {
            /* 0.07 less a death over 6, at most 0.5 less */
            f32 ease = (deaths - 6) * 0.0700000003f;
            if (ease > 0.5f) {
                ease = 0.5f;
            }
            ease = 1.0f - ease;
            factor *= ease;
        }
    }
    /* where he seldom dies: more under a measure of 50 with no deaths or one */
    if (hero_us.body_kind == 0 &&
        !(progress_flags_us[level_current_us][hero_us.area & 0xF] & 0x80)) {
        deaths = area_deaths_us[level_current_us][hero_us.area & 0xF];
        if (help_measure(level_current_us, hero_us.area) < 50 && deaths < 2) {
            if (deaths == 0) {
                factor *= 1.20000005f; /* x 1.2 with no deaths */
            } else if (deaths == 1) {
                factor *= 1.10000002f; /* x 1.1 with one */
            }
        }
    }
    if (hero_us.body_kind == 0 && damage > 0) {
        damage = (s32)(damage * factor + 0.5f);
        if (damage < 1) {
            damage = 1;
        }
    }
    hero_us.health -= damage;
    if (hero_us.health < 0) {
        hero_us.health = 0;
    }
    hud_health_show_us(360);
}
/* localdecomp:end func_L01_004DC1C0 */
