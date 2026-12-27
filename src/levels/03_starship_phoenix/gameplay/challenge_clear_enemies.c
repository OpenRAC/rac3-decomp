#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/challenge_clear_enemies.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_0032EDE0 */
extern void challenge_remove_group_enemies(struct Moby *, int);

/* Removes the live enemies of all three enemy groups. */
void challenge_clear_enemies(char *console)
{
    int i;
    for (i = 0; i < 3; i++)
        challenge_remove_group_enemies(console, i);
}
/* localdecomp:end func_L03_0032EDE0 */

/* localdecomp:start func_L03_0032EE30 */
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index_0032EE30;
__asm__(".extern D_L03_001DF9D8_0032EE30, 16");
extern void *challenge_enemy_record(void *);
extern void challenge_run_enemy_callback(s32, void *);

typedef struct {
    u8 pad[0xA8];
    s32 idx[1];
} ChallengeGroupListVars;

/* Calls the callback at offset 8 of the challenge record for every enemy of one group whose
   state is 2 or more. */
void challenge_remove_group_enemies(struct Moby *console, int group) {
    ChallengeGroupListVars *pvars = console->pvar;
    u16 *entry = moby_group_member_lists[pvars->idx[group]];
    s32 k;
    struct Moby *enemy;
    while (1) {
        k = pvars->idx[group];
        if ((k & 0xFF) == 0xFF) break;
        if (moby_group_last_index_0032EE30 < k) break;
        if (entry == 0) break;
        if (!((s16)entry[-1] >= 0 || entry == moby_group_member_lists[pvars->idx[group]])) break;
        enemy = moby_array + ((*entry & 0x7FFF) << 8);
        if (enemy == 0) break;
        if (enemy->state >= 2)
            challenge_run_enemy_callback(((ChallengeEnemyRecord *)challenge_enemy_record(enemy))->kill_callback, enemy);
        entry++;
    }
}
/* localdecomp:end func_L03_0032EE30 */

/* localdecomp:start func_L03_0032EF78 */
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;
extern void item_machine_init(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
} ChallengeClearEnemiesPvars;

/* Calls `item_machine_init` on every moby of the group whose index is at pvars+0xC0. */
void challenge_group_item_machines_init(struct Moby *console) {
    ChallengeClearEnemiesPvars *pvars = console->pvar;
    u16 *entry = moby_group_member_lists[pvars->unk_C0];
    s32 k;
    struct Moby *moby;
    while (1) {
        k = pvars->unk_C0;
        if ((k & 0xFF) == 0xFF) break;
        if (moby_group_last_index < k) break;
        if (entry == 0) break;
        if (!((s16)entry[-1] >= 0 || entry == moby_group_member_lists[k])) break;
        moby = moby_array + ((*entry & 0x7FFF) << 8);
        if (moby == 0) break;
        entry++;
        item_machine_init(moby);
    }
}
/* localdecomp:end func_L03_0032EF78 */
