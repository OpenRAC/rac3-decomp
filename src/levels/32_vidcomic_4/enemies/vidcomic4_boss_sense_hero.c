#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_sense_hero.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern u8 hero_position[];

/* localdecomp:start func_L32_003A40B0 */
typedef struct { u8 pad[0x80]; f32 x; f32 y; f32 z; } Vidcomic4BossHeroPosition;
extern Vidcomic4BossHeroPosition hero;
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

typedef struct {
    u8 pad0[0xA4];
    s32 fA4;
    u8 padA8[0x48];
    s32 fF0;
    u8 padF4[8];
    s32 fFC;
    s32 f100;
    u8 pad104[0x28];
    s32 f12C;
    u8 pad130[4];
    s32 f134;
    s32 f138;
} Vidcomic4BossSensePvars;

/* Refreshes the boss's view of the fight in its pvars: whether it is vulnerable, which way it
   faces, whether the hero is on that side and whether he is within melee range in x and height. */
void vidcomic4_boss_sense_hero(void *moby) {
    Vidcomic4BossSensePvars *pvars = *(Vidcomic4BossSensePvars **)((u8 *)moby + 0x68);

    pvars->fF0 = pvars->fA4 == 0;
    pvars->f134 = pvars->f100 != 0
        ? hero.x < *(f32 *)((u8 *)moby + 0x10) && *(f32 *)((u8 *)moby + 0x10) - vidcomic4_boss_melee_range_x < hero.x
        : *(f32 *)((u8 *)moby + 0x10) < hero.x && hero.x < *(f32 *)((u8 *)moby + 0x10) + vidcomic4_boss_melee_range_x;
    pvars->f138 = *(f32 *)((u8 *)moby + 0x18) - 0.5f < hero.z && hero.z < *(f32 *)((u8 *)moby + 0x18) + vidcomic4_boss_melee_range_height;
    pvars->f100 = fabs_asm(angle_sub(*(f32 *)((u8 *)moby + 0xF8), vidcomic4_boss_yaw_facing_neg_x)) < 1.5707964f;
    pvars->fFC = pvars->f100 != 0 ? hero.x < *(f32 *)((u8 *)moby + 0x10) : *(f32 *)((u8 *)moby + 0x10) < hero.x;
    if (pvars->f100 != 0) {
        pvars->f12C = fabs_asm(angle_sub(*(f32 *)((u8 *)moby + 0xF8), vidcomic4_boss_yaw_facing_neg_x)) < vidcomic4_boss_facing_tolerance;
    } else {
        pvars->f12C = fabs_asm(angle_sub(*(f32 *)((u8 *)moby + 0xF8), vidcomic4_boss_yaw_facing_pos_x)) < vidcomic4_boss_facing_tolerance;
    }
}
/* localdecomp:end func_L32_003A40B0 */
