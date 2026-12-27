#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/challenge_next_round.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern u8 *challenge_next_round(struct Moby *a0);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;

/* localdecomp:start func_L01_003B3430 */
extern unsigned char *moby_array[];

/* Returns the next moby in the round chain, whose index is the first word of the moby's pvars. */
unsigned char *challenge_next_round(struct Moby *moby) {
    struct ChallengeVars *vars = moby->pvar;
    return moby_array[0] + (vars->moby_index << 8);
}
/* localdecomp:end func_L01_003B3430 */

/* localdecomp:start func_L01_003B3450 */

/* Pushes the moby onto the tracked member list, loading its rounds-remaining count from its
   pvars. */
void challenge_track_member(s32 moby) {
    struct ChallengeTrackMemberRecord *vars = ((struct Moby *)moby)->pvar;
    s32 head = challenge_tracked_moby_head;
    s32 rounds = vars->rounds_50;
    vars->head = head;
    challenge_tracked_moby_head = moby;
    vars->rounds_54 = rounds;
}
/* localdecomp:end func_L01_003B3450 */

/* localdecomp:start func_L01_003B3470 */
extern s32 enemy_spawner_counts_for_win(struct Moby *);
extern s32 enemy_spawner_counts_for_loss(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ u8 *node;
} ChallengeNextRoundNodeVars;


/* Returns whether the moby belongs to the running round, by group or through the tracked list,
   and passes the success-member test (fail_side 0) or the failure-member test (fail_side 1). */
s32 challenge_member_check(struct Moby *moby, s32 fail_side) {
    struct Moby *round = (struct Moby *)challenge_current_round;
    struct Moby *node;
    if (round == 0) {
        return 0;
    }
    if (moby->group == ((struct ChallengeMemberCheckVars *)round->pvar)->unk_0C) {
        if (fail_side == 0) {
            if (enemy_spawner_counts_for_win(moby)) return 1;
        } else {
            if (enemy_spawner_counts_for_loss(moby)) return 1;
        }
        return 0;
    }
    for (node = (struct Moby *)challenge_tracked_moby_head; node != 0; ) {
        ChallengeNextRoundNodeVars *node_vars = node->pvar;
        if (node == moby) {
            if (fail_side == 0) {
                if (enemy_spawner_counts_for_win(moby)) return 1;
            } else {
                if (enemy_spawner_counts_for_loss(moby)) return 1;
            }
            return 0;
        }
        node = node_vars->node;
    }
    return 0;
}
/* localdecomp:end func_L01_003B3470 */

/* localdecomp:start func_L01_003B3508 */
extern u8 *level_cuboids_l01;

/* Returns the position of the cuboid named by the current round, or 0 if there is no round or no
   cuboid. */
u8 *challenge_round_cuboid_position(void) {
    struct Moby *round = (struct Moby *)challenge_current_round;
    s32 cuboid;
    if (round == 0) return 0;
    cuboid = ((struct ChallengeMemberCheckVars *)round->pvar)->cuboid;
    if (cuboid == -1) return 0;
    return level_cuboids_l01 + (cuboid << 7) + 0x30;
}
/* localdecomp:end func_L01_003B3508 */
