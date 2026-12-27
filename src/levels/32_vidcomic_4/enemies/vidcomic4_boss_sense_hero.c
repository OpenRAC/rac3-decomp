#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_sense_hero.h"
#include "pvars/vidcomic_4.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */

/* localdecomp:start func_L32_003A40B0 */
extern struct Hero hero;
extern f32 vidcomic4_boss_melee_range_x;
extern f32 vidcomic4_boss_melee_range_height;
extern f32 vidcomic4_boss_yaw_facing_neg_x;
extern f32 vidcomic4_boss_yaw_facing_pos_x;
extern f32 vidcomic4_boss_facing_tolerance;
extern f32 angle_sub(f32, f32);
__asm__(".extern D_L32_001DEA10, 4");
__asm__(".extern D_L32_001DEA14, 4");
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE934, 4");


/* Refreshes the boss's view of the fight in its pvars: whether it is vulnerable, which way it
   faces, whether the hero is on that side and whether he is within melee range in x and height. */
void vidcomic4_boss_sense_hero(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;

    pvars->unk_F0 = pvars->timer_A4 == 0;
    pvars->hero_near_x = pvars->facing != 0
        ? hero.pos.x < moby->position.x && moby->position.x - vidcomic4_boss_melee_range_x < hero.pos.x
        : moby->position.x < hero.pos.x && hero.pos.x < moby->position.x + vidcomic4_boss_melee_range_x;
    pvars->hero_near_z = moby->position.z - 0.5f < hero.pos.z && hero.pos.z < moby->position.z + vidcomic4_boss_melee_range_height;
    pvars->facing = fabs_asm(angle_sub(moby->rotation.z, vidcomic4_boss_yaw_facing_neg_x)) < 1.5707964f;
    pvars->unk_FC = pvars->facing != 0 ? hero.pos.x < moby->position.x : moby->position.x < hero.pos.x;
    if (pvars->facing != 0) {
        pvars->unk_12C = fabs_asm(angle_sub(moby->rotation.z, vidcomic4_boss_yaw_facing_neg_x)) < vidcomic4_boss_facing_tolerance;
    } else {
        pvars->unk_12C = fabs_asm(angle_sub(moby->rotation.z, vidcomic4_boss_yaw_facing_pos_x)) < vidcomic4_boss_facing_tolerance;
    }
}
/* localdecomp:end func_L32_003A40B0 */
