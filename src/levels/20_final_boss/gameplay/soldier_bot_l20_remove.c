#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_remove.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"


/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_l20_remove(struct Moby *, s32);
extern void moby_remove(void *);

/* localdecomp:start func_L20_003FE9C0 */
typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 pad1[0x368];
    /* 0x39C */ s32 counter;
    /* 0x3A0 */ u8 pad2[0x4C];
    /* 0x3EC */ void *unk_3EC;
} SoldierBotL20RemoveVars;
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L20_001E029C, 16");
extern s32 moby_group_total;
extern s32 moby_group_total_003FE9C0;
__asm__(".extern D_L20_001E02D8_003FE9C0, 16");
extern u8 final_boss_zero_vector[8];
__asm__(".extern D_L20_001D66B0, 16");
extern void moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed(void *, s32, s32);
extern void alert_group_e81e0(s32, s32);

/* Removes the companion moby and, if byte +0xBC is 0, alerts the moby's group. Unless quiet is
   nonzero, it first bursts both mobys apart, reports the kill if health is gone, and increments
   the counter at pvars +0x39C of every member of the group. */
void soldier_bot_l20_remove(struct Moby *moby, s32 quiet) {
    struct SoldierBotVars *pvars = moby->pvar;
    s16 *member;
    s16 *group;
    u8 *mobys;
    s32 i;

    if (quiet == 0) {
        moby_debris_throw((s32)moby, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        if (&pvars->torso->bsphere != 0) {
            moby_debris_throw((s32)&pvars->torso->bsphere, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        }
        if (pvars->damage.health <= 0.0f) {
            moby_killed(moby, 0, 3);
        }
        i = moby->group;
        group = moby_groups[i];
        if (group != 0 && i < moby_group_total) {
            u8 *mobys = moby_array;
            member = group;
            do {
                (*(SoldierBotL20RemoveVars **)&mobys[((*(u16 *)member & 0x7FFF) << 8) + 0x68])->counter++;
            } while (*member++ >= 0);
        }
    }
    if (&pvars->torso->bsphere != 0) {
        moby_remove(&pvars->torso->bsphere);
        pvars->torso = 0;
    }
    if (moby->class_byte == 0) {
        s32 j = moby->group;
        if (j < moby_group_total_003FE9C0 && moby_groups[j] != 0) {
            alert_group_e81e0(j, 0);
        }
    }
}
/* localdecomp:end func_L20_003FE9C0 */
