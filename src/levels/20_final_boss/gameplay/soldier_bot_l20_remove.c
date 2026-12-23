#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_remove.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } SoldierBotL20AnimVars;
typedef struct { u8 pad0[0x68]; SoldierBotL20AnimVars *x68; } SoldierBotL20Moby;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_l20_remove(u8 *, s32);
extern void moby_remove(void *);

/* localdecomp:start func_L20_003FE9C0 */
typedef struct { u8 pad0[0x30]; f32 x30; u8 pad1[0x368]; s32 x39C; u8 pad2[0x4C]; void *x3EC; } SoldierBotL20RemoveVars;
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
extern void moby_remove(void *);
extern void alert_group_e81e0(s32, s32);

/* Removes the companion moby and, if byte +0xBC is 0, alerts the moby's group. Unless quiet is
   nonzero, it first bursts both mobys apart, reports the kill if health is gone, and increments
   the counter at pvars +0x39C of every member of the group. */
void soldier_bot_l20_remove(u8 *moby, s32 quiet) {
    SoldierBotL20RemoveVars *pvars = *(SoldierBotL20RemoveVars **)(moby + 0x68);
    s16 *member;
    s16 *group;
    u8 *mobys;
    s32 i;

    if (quiet == 0) {
        moby_debris_throw((s32)moby, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        if (pvars->x3EC != 0) {
            moby_debris_throw((s32)pvars->x3EC, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        }
        if (pvars->x30 <= 0.0f) {
            moby_killed(moby, 0, 3);
        }
        i = moby[0x21];
        group = moby_groups[i];
        if (group != 0 && i < moby_group_total) {
            u8 *mobys = moby_array;
            member = group;
            do {
                (*(SoldierBotL20RemoveVars **)&mobys[((*(u16 *)member & 0x7FFF) << 8) + 0x68])->x39C++;
            } while (*member++ >= 0);
        }
    }
    if (pvars->x3EC != 0) {
        moby_remove(pvars->x3EC);
        pvars->x3EC = 0;
    }
    if (moby[0xBC] == 0) {
        s32 j = moby[0x21];
        if (j < moby_group_total_003FE9C0 && moby_groups[j] != 0) {
            alert_group_e81e0(j, 0);
        }
    }
}
/* localdecomp:end func_L20_003FE9C0 */
