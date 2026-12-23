#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_003EDA60 */
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *dst, s32 val, s32 size);
extern void squad_bot_set_team_colour(u8 *m, s32 a1);
extern f32 raycast_down_height_front(void *pos, s32 a1, s32 a2, f32 f);
extern void target_registry_add(s32 a0, s32 team);
extern s32 rand_below_mp(s32 n);
extern void moby_update_bounds(u8 *m);
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
/* what `team_code_table` points to: a table of s32 at +0x88 */
typedef struct {
    s32 pad[0x22];
    s32 x[1];
} SquadTeamSlotTable;
extern SquadTeamSlotTable *team_code_table[];

/* squad_bot_net_create: Create callback of the squad bot class 0x109D (registered with net_class_register by the group maps): takes or spawns the moby the message names, clears its pVar (0x3E0 bytes), sets team colour, position, pointer table, leader flag (0x539 from the message), team and the follow data, adds it to the target registry and hides it unless it is the leader.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message.
 * @return the squad bot moby, or 0.
 */
u8 *squad_bot_net_create(s32 uid, s32 a1, u8 *msg) {
    s32 *hdr = (s32 *)(msg + 8);
    s32 *body = (s32 *)(msg + 0x28);
    f32 *start = (f32 *)(msg + 0x18);
    u8 *moby;
    u8 *pvar;
    u8 *cls;

    moby = moby_guber_attach(0x109D, hdr[1], *(s32 *)(msg + 4), net_msg_from_console(msg), body[6]);
    if (moby != 0) {
        *(u16 *)(moby + 0x34) |= 0x20;
        fill_words(*(u8 **)(moby + 0x68), 0, 0x3E0);
        squad_bot_set_team_colour(moby, -1);
        if (*local_player_count_ptr >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        *(f32 *)(moby + 0x10) = start[0];
        *(f32 *)(moby + 0x14) = start[1];
        *(f32 *)(moby + 0x18) = start[2];
        *(f32 *)(moby + 0x1C) = start[3];
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        pvar = *(u8 **)(moby + 0x68);
        *(s32 *)(pvar + 0x2A8) = body[0];
        *(s32 *)(pvar + 0x2AC) = body[1];
        *(u8 **)(pvar + 0x1C) = pvar + 0x70;
        *(u8 **)(pvar + 0xC) = pvar + 0x220;
        *(u8 **)(pvar + 0x0) = pvar + 0x30;
        *(u8 **)(pvar + 0x10) = pvar + 0x160;
        *(s32 *)(pvar + 0x264) = body[2];
        *(u8 *)(pvar + 0x33D) = *(u8 *)(body + 3);
        *(s32 *)(pvar + 0x2C0) = body[4];
        if (*(u8 *)(pvar + 0x33D) == 1) {
            *(s32 *)(pvar + 0x2B8) = body[5];
            *(s32 *)(pvar + 0x30C) = 0;
            *(s32 *)(pvar + 0x280) = 0;
            squad_bot_set_team_colour(moby, *(s32 *)(pvar + 0x2C0));
        } else {
            if (*(s32 *)(pvar + 0x2A8) != -1) {
                *(s32 *)(pvar + 0x2C0) = team_code_table[0]->x[*(s32 *)(pvar + 0x2A8)];
            }
            *(s32 *)(pvar + 0x2B8) = -1;
            *(u8 *)(pvar + 0x33D) = 1;
            *(s32 *)(pvar + 0x2C4) = body[5];
            squad_bot_set_team_colour(moby, *(s32 *)(pvar + 0x2C0));
        }
        if (*(s32 *)(pvar + 0x2A8) != -1) {
            *(s32 *)(pvar + 0x2C0) = team_code_table[0]->x[*(s32 *)(pvar + 0x2A8)];
        }
        if (*(s32 *)(pvar + 0x2C0) != -1) {
            target_registry_add(uid, *(s32 *)(pvar + 0x2C0));
        }
        if (rand_below_mp(4000) > 3000) {
            *(u16 *)(moby + 0x34) |= 0x8000;
        }
        if (*(s32 *)(pvar + 0x264) != 0x539) {
            cls = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(u16 *)(moby + 0x34) |= *(u16 *)(cls + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(cls + 0x10);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L41_003EDA60 */
