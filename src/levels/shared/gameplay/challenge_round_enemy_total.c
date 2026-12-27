#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_enemy_total.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern s32 challenge_round_enemy_total(struct Moby *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 enemy_spawner_counts_for_loss(u8 *);

/* localdecomp:start func_L01_003B3548 */
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_003B3548, 16");
extern s32 moby_group_total;
extern s16 *moby_groups[];
extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
extern u8 *moby_class_table[];
extern s32 enemy_spawner_counts_for_loss(u8 *a0);
extern s32 enemy_spawner_total_enemies(struct Moby *a0);

/* Totals `enemy_spawner_total_enemies` over the round's group members that are not failure members and whose
   spawned class is of kind 5 or 0x194C. */
s32 challenge_round_enemy_total(struct Moby *moby) {
    struct ChallengeVars *vars = moby->pvar;
    s32 total = 0;
    s16 *member;
    if (vars->moby_group_index != -1) {
        for (member = moby_groups[vars->moby_group_index];
             (vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[vars->moby_group_index]);
             member++) {
            struct Moby *member_moby = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
            s32 spawn_class;
            u8 class_slot;
            if (member_moby == 0) break;
            spawn_class = *(s32 *)member_moby->pvar;
            class_slot = moby_class_slots_l01[spawn_class];
            if (moby_class_slot_ids[class_slot] != spawn_class ? spawn_class != 0x194C : moby_class_table[class_slot][0x46] != 5) continue;
            if (enemy_spawner_counts_for_loss(member_moby) == 0) total += enemy_spawner_total_enemies((struct Moby *)member_moby);
        }
    }
    return total;
}
/* localdecomp:end func_L01_003B3548 */
