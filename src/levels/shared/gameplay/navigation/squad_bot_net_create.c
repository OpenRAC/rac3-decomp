#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L41_003EDA60 */
extern s32 net_msg_from_console(struct MsgRecord3 *msg);
extern struct Moby *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *dst, s32 val, s32 size);
extern void squad_bot_set_team_colour(struct Moby *m, s32 a1);
extern f32 raycast_down_height_front(void *pos, s32 a1, s32 a2, f32 f);
extern void target_registry_add(s32 a0, s32 team);
extern s32 rand_below_mp(s32 n);
extern void moby_update_bounds(struct Moby *m);
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
/* what `team_code_table` points to: a table of s32 at +0x88 */
extern struct TeamCodeTable *team_code_table[];

/*
 * Create callback of the squad bot class 0x109D (registered with net_class_register by the group
 * maps): takes or spawns the moby the message names, clears its pVar (0x3E0 bytes), sets team
 * colour, position, pointer table, leader flag (0x539 from the message), team and the follow data,
 * adds it to the target registry and hides it unless it is the leader.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message.
 * @return the squad bot moby, or 0.
 */
struct Moby *squad_bot_net_create(s32 uid, s32 a1, struct MsgRecord3 *msg) {
    s32 *hdr = (s32 *)msg->unk_08;
    struct SquadBotNetBody *body = ((u8 *)msg + 0x28);
    f32 *start = (f32 *)&msg->unk_18;
    struct Moby *moby;
    struct SquadBotVars *pvar;
    struct MobyClass *cls;

    moby = moby_guber_attach(0x109D, hdr[1], msg->unk_04, net_msg_from_console(msg), body->moby);
    if (moby != 0) {
        moby->mode_flags |= 0x20;
        fill_words(moby->pvar, 0, 0x3E0);
        squad_bot_set_team_colour(moby, -1);
        if (*local_player_count_ptr >= 2) {
            moby->lod_dist = 1;
        }
        moby->position.x = start[0];
        moby->position.y = start[1];
        moby->position.z = start[2];
        moby->position.w = start[3];
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        pvar = moby->pvar;
        pvar->unk_2A8 = body->unk_00;
        pvar->unk_2AC = body->unk_04;
        pvar->half_width2 = &pvar->half_width;
        pvar->unk_0C = &pvar->unk_11C[260];
        pvar->unk_00 = &pvar->unk_20[16];
        pvar->unk_10 = &pvar->unk_11C[68];
        pvar->unk_264 = body->unk_08;
        pvar->unk_33D = body->unk_0C;
        pvar->team = body->team;
        if (pvar->unk_33D == 1) {
            pvar->map_path_index = body->map_path_index;
            pvar->best_index = 0;
            pvar->unk_280 = 0;
            squad_bot_set_team_colour(moby, pvar->team);
        } else {
            if (pvar->unk_2A8 != -1) {
                pvar->team = team_code_table[0]->tbl[pvar->unk_2A8];
            }
            pvar->map_path_index = -1;
            pvar->unk_33D = 1;
            pvar->map_path_index2 = body->map_path_index;
            squad_bot_set_team_colour(moby, pvar->team);
        }
        if (pvar->unk_2A8 != -1) {
            pvar->team = team_code_table[0]->tbl[pvar->unk_2A8];
        }
        if (pvar->team != -1) {
            target_registry_add(uid, pvar->team);
        }
        if (rand_below_mp(4000) > 3000) {
            moby->mode_flags |= 0x8000;
        }
        if (pvar->unk_264 != 0x539) {
            cls = moby->pclass;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= cls->mode_flags & 0x1000;
            moby->collision = cls->collision;
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L41_003EDA60 */
