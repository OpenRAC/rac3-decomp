#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/* declared by functions of L40_003D88A8.c, which this file was cut from */
extern void fill_words(void *, s32, s32);

/* localdecomp:start func_L40_003D8E88 */
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 update_dist;
    u8 pad31;
    u16 draw_dist;
    u16 mode_flags;
    u8 pad36[0x2C];
    u8 lod_dist;
    u8 pad63[5];
    u8 *pvar;
} BallBotSpawnerMoby;
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 net_msg_from_console(struct MsgRecord3 *msg);
extern BallBotSpawnerMoby *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void moby_update_bounds(void *m);

/*
 * The Ball Bot spawner class's (0x19F6) network create callback: attaches the moby
 * (moby_guber_attach with the message's index), then sets it up, keeping the pVar's
 * +0x1C4/+0x1C8/+0x1CC/+0x1D0 values across a clear of +0x1A4.. (0x48 bytes) and a minimum of 0xFA
 * in +0x1CC.
 * @param create_msg the create message
 * @return the moby, or 0.
 */
BallBotSpawnerMoby *ball_bot_spawner_net_create(s32 unused0, s32 unused1, struct MsgRecord3 *create_msg) {
    BallBotSpawnerMoby *moby;
    struct BallBotSpawnerNetVars *pvar;
    f32 saved_health, saved_range;
    s32 saved_spawn_delay, s17;

    s32 index = create_msg->unk_18;
    s32 *h = (s32 *)create_msg->unk_08;
    moby = moby_guber_attach(0x19F6, h[1], create_msg->unk_04, net_msg_from_console(create_msg), index);
    if (moby != 0) {
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        moby->mode_flags |= 0x20;
        pvar = moby->pvar;
        if (*mp_local_player_count >= 2) {
            moby->lod_dist = 1;
        }
        pvar->unk_1C0 = 0;
        moby->state = 0;
        pvar->state = 0;
        saved_health = pvar->saved_health3;
        saved_spawn_delay = pvar->saved_spawn_delay;
        saved_range = pvar->current_target;
        s17 = pvar->unk_1D0;
        fill_words(pvar->unk_1A4, 0, 0x48);
        pvar->unk_1D0 = s17;
        pvar->unk_1B0 = 2;
        pvar->current_target = saved_range;
        pvar->saved_health3 = saved_health;
        pvar->saved_health = saved_health;
        pvar->saved_spawn_delay = (saved_spawn_delay > 0xF9) ? saved_spawn_delay : 0xFA;
        pvar->saved_health2 = (s32)saved_health;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003D8E88 */
