#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_start.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void moby_set_state(s32, s32, s32);
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;

/* localdecomp:start func_L01_003B3098 */
extern void moby_set_triggered(u8 *, s32);
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_003B3098, 16");
extern s16 *moby_groups[];
extern s32 moby_group_total;
extern u8 *moby_array_003B3098;
__asm__(".extern D_L01_001E001C_003B3098, 16");
extern void enemy_spawner_activate(u8 *);
extern void challenge_hud_build(u8 *, u8 *);
extern void mission_voice_queue_add(u8 *);

/* Starts a round: makes it the current one, records the start frame, activates every member of
   its group, builds the HUD and enters state 2. */
void challenge_round_start(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s16 *member;

    challenge_current_round = (s32)moby;
    moby_set_triggered(moby, 1);
    *(s32 *)(vars + 4) = frame_counter;
    if (*(s32 *)(vars + 0xC) != -1) {
        member = moby_groups[*(s32 *)(vars + 0xC)];
        while ((*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= moby_group_total && member != 0 &&
               (member[-1] >= 0 || member == moby_groups[*(s32 *)(vars + 0xC)])) {
            u8 *member_moby = moby_array_003B3098 + ((*(u16 *)member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            enemy_spawner_activate(member_moby);
            member++;
        }
    }
    challenge_hud_build(moby, vars);
    mission_voice_queue_add(moby);
    *(u16 *)(moby + 0x34) &= ~2;
    *(s32 *)(vars + 0x2C) = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 2, -1);
}
/* localdecomp:end func_L01_003B3098 */

/* localdecomp:start func_L01_003B31B8 */
extern void challenge_hud_release(void *a, u8 *b);
extern void moby_set_triggered(u8 *, s32);
extern void enemy_spawner_stop(u8 *obj);
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
extern s32 moby_group_total;
extern s16 *moby_groups[];
extern u8 *moby_array_003B31B8;
__asm__(".extern D_L01_001E001C_003B31B8, 16");

/* Ends a round: hides the HUD and clears the current round; if there is no next round, or it is
   the end moby, empties the tracked list, else counts down each tracked moby and unlinks those
   that reach zero. It then resets the group members and enters state 1. */
void challenge_round_end(void *moby, u8 *next_round) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 *node;
    s16 *member;
    challenge_hud_release(moby, vars);
    challenge_current_round = 0;
    moby_set_triggered(moby, 0);
    if (next_round == 0 || *(s16 *)(next_round + 0xAA) == 0x19E4) {
        node = (u8 *)challenge_tracked_moby_head;
        challenge_message_text_id = 0;
        challenge_message_amount = 0;
        challenge_message_item = 0;
        challenge_message_extra_phrase = 0;
        challenge_message_frame = 0;
        if (node != 0) {
            do {
                u8 *q = *(u8 **)(node + 0x68);
                node = *(u8 **)(q + 0x58);
                *(s32 *)(q + 0x58) = 0;
                *(s32 *)(q + 0x54) = 0;
            } while (node != 0);
            challenge_tracked_moby_head = 0;
        }
    } else {
        node = (u8 *)challenge_tracked_moby_head;
        if (node != 0) {
            u8 *list_head = node;
            u8 *previous_node = 0;
            u8 *q;
            do {
                q = *(u8 **)(node + 0x68);
                if (--*(s32 *)(q + 0x54) == 0) {
                    node = *(u8 **)(q + 0x58);
                    if (previous_node != 0) {
                        q = *(u8 **)(previous_node + 0x68);
                        *(u8 **)(q + 0x58) = node;
                    } else {
                        *(u8 **)(q + 0x58) = 0;
                        list_head = node;
                    }
                } else {
                    previous_node = node;
                    node = *(u8 **)(q + 0x58);
                }
            } while (node != 0);
            challenge_tracked_moby_head = (s32)list_head;
        }
    }
    if (*(s32 *)(vars + 0xC) != -1) {
        for (member = moby_groups[*(s32 *)(vars + 0xC)];
             (*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[*(s32 *)(vars + 0xC)]);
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
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
} ChallengeRoundGroupVars;
extern u16 *moby_groups_003B3368[];
extern s32 moby_group_total;
__asm__(".extern D_L01_001E001C, 16");
extern void enemy_spawner_release_carrier(u8 *);

/* Runs `enemy_spawner_release_carrier` on every member of the round's group. */
void challenge_round_release_carriers(u8 *moby) {
    ChallengeRoundGroupVars *vars = *(ChallengeRoundGroupVars **)(moby + 0x68);
    u16 *member;
    u8 *member_moby;

    if (vars->f0C != -1) {
        member = moby_groups_003B3368[vars->f0C];
        while ((vars->f0C & 0xFF) != 0xFF && vars->f0C <= moby_group_total && member != 0 && ((s16)member[-1] >= 0 || member == moby_groups_003B3368[vars->f0C])) {
            member_moby = moby_array + ((*member & 0x7FFF) << 8);
            if (member_moby == 0) break;
            enemy_spawner_release_carrier(member_moby);
            member++;
        }
    }
}
/* localdecomp:end func_L01_003B3368 */
