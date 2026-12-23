#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004DFEA0 (src/levels/shared/L01_004DF428.c): 300 -> 360 */
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
extern HeroBlock hero_us;

/* localdecomp:start func_L01_004DC1C0 */
typedef struct {
    u8 pad0[0x25E4];
    u8 critter_mode;
    u8 pad25E5[0x25F7 - 0x25E5];
    u8 area;
    u8 pad25F8[0x2850 - 0x25F8];
    s32 health;
} HeroDamageState;
extern s16 armor_worn_us[]; /* the armor worn, 0-4 */
extern s32 level_current_us; /* the level */
extern u8 progress_flags_us[][16]; /* each level's areas' flags: 0x80 no help */
extern s32 area_deaths_us[][16]; /* each level's areas' deaths */
extern f32 hero_armor_damage_factor(s32 armor); /* the armor's damage factor */
extern s32 help_measure(s32 level, s32 area);
extern void func_003E4D10(s32 frames);

/* hero_damage: health -= damage x the armor's factor x the help measure's, rounded, at least
   1; never below 0. */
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
    if ((*(HeroDamageState *)&hero_us).critter_mode == 0 &&
        !(progress_flags_us[level_current_us][(*(HeroDamageState *)&hero_us).area & 0xF] & 0x80)) {
        deaths = area_deaths_us[level_current_us][(*(HeroDamageState *)&hero_us).area & 0xF];
        if (help_measure(level_current_us, (*(HeroDamageState *)&hero_us).area) > 250 && deaths > 6) {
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
    if ((*(HeroDamageState *)&hero_us).critter_mode == 0 &&
        !(progress_flags_us[level_current_us][(*(HeroDamageState *)&hero_us).area & 0xF] & 0x80)) {
        deaths = area_deaths_us[level_current_us][(*(HeroDamageState *)&hero_us).area & 0xF];
        if (help_measure(level_current_us, (*(HeroDamageState *)&hero_us).area) < 50 && deaths < 2) {
            if (deaths == 0) {
                factor *= 1.20000005f; /* x 1.2 with no deaths */
            } else if (deaths == 1) {
                factor *= 1.10000002f; /* x 1.1 with one */
            }
        }
    }
    if ((*(HeroDamageState *)&hero_us).critter_mode == 0 && damage > 0) {
        damage = (s32)(damage * factor + 0.5f);
        if (damage < 1) {
            damage = 1;
        }
    }
    (*(HeroDamageState *)&hero_us).health -= damage;
    if ((*(HeroDamageState *)&hero_us).health < 0) {
        (*(HeroDamageState *)&hero_us).health = 0;
    }
    func_003E4D10(360);
}
/* localdecomp:end func_L01_004DC1C0 */
