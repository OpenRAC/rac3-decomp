#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_start.h"
#include "pvars/levels.h"
#include "pvars/shared_enemies.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(struct Moby *a0);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;

/* localdecomp:start func_L01_003B3098 */
extern void moby_set_triggered(struct Moby *, s32);
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_003B3098, 16");
extern s16 *moby_groups[];
extern s32 moby_group_total;
extern u8 *moby_array_003B3098;
__asm__(".extern D_L01_001E001C_003B3098, 16");
extern void enemy_spawner_activate(u8 *);
extern void challenge_hud_build(struct Moby *, struct ChallengeVars *);
extern void mission_voice_queue_add(struct Moby *);

/* Starts a round: makes it the current one, records the start frame, activates every member of
   its group, builds the HUD and enters state 2. */
void challenge_round_start(struct Moby *moby) {
    struct ChallengeVars *vars = moby->pvar;
    s16 *member;

    challenge_current_round = (s32)moby;
    moby_set_triggered(moby, 1);
    vars->unk_04 = frame_counter;
    if (vars->moby_group_index != -1) {
        member = moby_groups[vars->moby_group_index];
        while ((vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && member != 0 &&
               (member[-1] >= 0 || member == moby_groups[vars->moby_group_index])) {
            u8 *member_moby = moby_array_003B3098 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            enemy_spawner_activate(member_moby);
            member++;
        }
    }
    challenge_hud_build(moby, vars);
    mission_voice_queue_add(moby);
    moby->mode_flags &= ~2;
    vars->unk_2C = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 2, -1);
}
/* localdecomp:end func_L01_003B3098 */

/* localdecomp:start func_L01_003B31B8 */
extern void challenge_hud_release(void *a, struct Challenge2Vars *b);
extern void enemy_spawner_stop(struct Moby *obj);
extern u8 *moby_array_003B31B8;
__asm__(".extern D_L01_001E001C_003B31B8, 16");

/* Ends a round: hides the HUD and clears the current round; if there is no next round, or it is
   the end moby, empties the tracked list, else counts down each tracked moby and unlinks those
   that reach zero. It then resets the group members and enters state 1. */
void challenge_round_end(struct Moby *moby, struct Moby *next_round) {
    struct Challenge2Vars *vars = moby->pvar;
    struct Moby *node;
    s16 *member;
    challenge_hud_release(moby, vars);
    challenge_current_round = 0;
    moby_set_triggered(moby, 0);
    if (next_round == 0 || next_round->oclass == 0x19E4) {
        node = (struct Moby *)challenge_tracked_moby_head;
        challenge_message_text_id = 0;
        challenge_message_amount = 0;
        challenge_message_item = 0;
        challenge_message_extra_phrase = 0;
        challenge_message_frame = 0;
        if (node != 0) {
            do {
                struct ChallengeRoundEndVars *q = node->pvar;
                node = &q->node->bsphere;
                q->node = 0;
                q->timer = 0;
            } while (node != 0);
            challenge_tracked_moby_head = 0;
        }
    } else {
        node = (struct Moby *)challenge_tracked_moby_head;
        if (node != 0) {
            u8 *list_head = node;
            struct Moby *previous_node = 0;
            struct ChallengeRoundEndVars *q;
            do {
                q = node->pvar;
                if (--q->timer == 0) {
                    node = &q->node->bsphere;
                    if (previous_node != 0) {
                        q = previous_node->pvar;
                        q->node = node;
                    } else {
                        q->node = 0;
                        list_head = node;
                    }
                } else {
                    previous_node = node;
                    node = &q->node->bsphere;
                }
            } while (node != 0);
            challenge_tracked_moby_head = (s32)list_head;
        }
    }
    if (vars->moby_group_index != -1) {
        for (member = moby_groups[vars->moby_group_index];
             (vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[vars->moby_group_index]);
             member++) {
            node = moby_array_003B31B8 + ((*(u16 *)member & 0x7FFF) << 8);
            if (node == 0) break;
            enemy_spawner_stop(node);
        }
    }
    ((void (*)(void *, s32, s32))moby_set_state)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B31B8 */

/* localdecomp:start func_L01_003B3368 */
extern u16 *moby_groups_003B3368[];
__asm__(".extern D_L01_001E001C, 16");
extern void enemy_spawner_release_carrier(u8 *);

/* Runs `enemy_spawner_release_carrier` on every member of the round's group. */
void challenge_round_release_carriers(struct Moby *moby) {
    struct ChallengeVars *vars = moby->pvar;
    u16 *member;
    u8 *member_moby;

    if (vars->moby_group_index != -1) {
        member = moby_groups_003B3368[vars->moby_group_index];
        while ((vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && member != 0 && ((s16)member[-1] >= 0 || member == moby_groups_003B3368[vars->moby_group_index])) {
            member_moby = moby_array + ((*member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            enemy_spawner_release_carrier(member_moby);
            member++;
        }
    }
}
/* localdecomp:end func_L01_003B3368 */
