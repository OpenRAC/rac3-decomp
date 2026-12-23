#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* types of `soldier_bot_l20_alert_group`, from upstream's L20_003FB630.c */
typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_ *pv[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x400]; s8 c[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; u32 u[0x100]; f32 f[0x100]; void *p[0x100]; Mo *mp[0x100]; u128_t q[0x40]; } Pv;

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } SoldierBotL20AnimVars;
typedef struct { u8 pad0[0x68]; SoldierBotL20AnimVars *x68; } SoldierBotL20Moby;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_l20_alert_group(Mo *m);

/* declarations `soldier_bot_l20_alert_group`'s C had before it in L20_003FB630.c */
extern Mo *moby_array;
extern s32 moby_group_total;
extern s16 *moby_groups[];
/* localdecomp:start func_L20_003FEDF0 */
/* Sets the flag at pvars +0x3D8 on every member of the moby's group that has the same class as
   the moby. */
void soldier_bot_l20_alert_group(Mo *moby) {
    u16 *member;

    if (moby->b[0x21] == 0xFF) {
        return;
    }
    member = (u16 *)moby_groups[moby->b[0x21]];
    while (moby->b[0x21] != 0xFF && moby->b[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == (u16 *)moby_groups[moby->b[0x21]])) {
        Mo *other = &moby_array[*member & 0x7FFF];
        if (other == 0) {
            break;
        }
        member++;
        if (other->h[0xAA / 2] == moby->h[0xAA / 2]) {
            other->pv[0x68 / 4]->uh[0x3D8 / 2] = 1;
        }
    }
}
/* localdecomp:end func_L20_003FEDF0 */
