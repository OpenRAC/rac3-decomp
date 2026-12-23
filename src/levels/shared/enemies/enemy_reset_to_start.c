#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_00351148 */
/* follows `tyhrranoid_three_eyed_go_dormant` (src/levels/shared/L04_00362CE0.c) */
typedef int Q_00351148 __attribute__((mode(TI)));
extern u8 *moby_damage_record(void *);
extern s32 moby_reaction_vars(u8 *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Resets the enemy to its saved start position and angles: full health, hit and target data
   cleared, sounds stopped, then state 7. */
void enemy_reset_to_start(u8 *moby) {
    u8 *vars;
    u8 *damage_record;
    u8 *hit_data;

    vars = *(u8 **)(moby + 0x68);
    moby[0x7F] = 0;
    damage_record = moby_damage_record(moby);
    *(f32 *)damage_record = *(s16 *)(damage_record + 4);
    hit_data = moby_reaction_vars(moby);
    *(s16 *)(hit_data + 0x38) = 0;
    hit_data[7] = 0;
    hit_data[9] = 0;
    hit_data[8] = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & ~0x1000;
    moby_sounds_stop(moby, 1);
    *(Q_00351148 *)(moby + 0x10) = *(Q_00351148 *)(vars + 0x260);
    *(Q_00351148 *)(moby + 0xF0) = *(Q_00351148 *)(vars + 0x270);
    moby_set_state(moby, 7, 4);
}
/* localdecomp:end func_L07_00351148 */
