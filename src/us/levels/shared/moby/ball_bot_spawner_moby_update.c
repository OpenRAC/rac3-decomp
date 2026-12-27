#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `ball_bot_spawner_moby_update`. Constants changed from PAL to NTSC-U: 418 ->
 * 501.
 */
/* localdecomp:start func_L40_003D86B8 */

extern struct MpMatchSettings *D_L40_002417C0;
__asm__(".extern D_L40_002417C0, 16");
extern u8 *D_L40_002485DC_003D86B8;
__asm__(".extern D_L40_002485DC_003D86B8, 4");
extern u8 *moby_array_base_us;
__asm__(".extern D_L40_002485DC, 16");
extern s32 ranger_debris_pieces_us;
__asm__(".extern D_L40_00242AB0, 16");
extern s32 net_time_us[];
extern s32 hand_ticks_us __attribute__((section(".data")));

extern void moby_remove_us(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void fill_words_us(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void autoaim_table_add(void *, s32);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern s32 net_next_object_id_us(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console_us(s32);
extern void ball_bot_spawner_net_update_us(u8 *);
extern void ball_bot_spawner_net_think_us(u8 *);
extern void ball_bot_spawner_net_create(void);
extern void ball_bot_net_update_us(void);
extern void ball_bot_net_think_us(void);
extern void ball_bot_net_create(void);

/*
 * Multiplayer net-sync update for a moby: while setting up it registers message handlers (0x19F6,
 * 0x109A), sends its index in a message, tracks a sync state, and on state 0x25 spawns debris and
 * removes it.
 */
void ball_bot_spawner_moby_update_us(struct Moby *moby) {
    struct BallBotSpawnerMobyVars *pv = moby->pvar;
    struct Moby *m;

    if (pv->unk_1A0 == -1 && moby->state == 0) {
        if (D_L40_002417C0->options.droids == 0) {
            if (pv->unit_index != -1) {
                moby_remove_us(D_L40_002485DC_003D86B8 + (pv->unit_index << 8));
            }
            moby_remove_us(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        moby->state = 0x26;
        pv->unk_1B0 = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        if (pv->unit_index != -1) {
            autoaim_table_add(D_L40_002485DC_003D86B8 + (pv->unit_index << 8), -1);
        }
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    if (pv->unk_1B0 == 0) {
        if (D_L40_002417C0->options.droids == 0) {
            if (pv->unit_index != -1) {
                moby_remove_us(D_L40_002485DC_003D86B8 + (pv->unit_index << 8));
            }
            moby_remove_us(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        pv->unk_1B0 = 1;
        moby->position.z = raycast_down_height_us(&moby->position, 0, 0, 0.5f);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->update_dist = 0xFF;
        moby_sounds_stop_mp(moby, 1);
        if (pv->unit_index != -1) {
            autoaim_table_add(D_L40_002485DC_003D86B8 + (pv->unit_index << 8), -1);
            m = (struct Moby *)moby_array_base_us;
            m[pv->unit_index].mode_flags |= 0x41;
            m[pv->unit_index].mode_flags &= 0xEFFF;
            m[pv->unit_index].collision = 0;
            moby_sounds_stop_mp((u8 *)m + (pv->unit_index << 8), 1);
        }
    } else if (moby_owned_by_console_us(((u8 *)moby - D_L40_002485DC_003D86B8) >> 8) != 0) {
        if (pv->unk_1B0 == 1) {
            if (pv->unk_1D8 == 1 && hand_ticks_us >= 3) {
                moby_remove_us(moby);
                return;
            }
            {
            struct MsgRecord *msg = (struct MsgRecord *)net_msg_alloc();
            u8 *q;
            s32 off;

            if (msg == 0) {
                return;
            }
            off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(0, net_next_object_id_us(2), net_time_us[0] + 0x1F4, 0x19F6, msg);
            q = (u8 *)msg + off;
            *(s32 *)q = ((u8 *)moby - moby_array_base_us) >> 8;
            q += 4;
            msg->msg = q - (u8 *)msg;
            }
            pv->unk_1B0 = 2;
            net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
            net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
            pv->counter = 0;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
        }
    } else if (pv->unk_1B0 == 1) {
        if (pv->unk_1D8 == 1 && hand_ticks_us >= 3) {
            moby_remove_us(moby);
            return;
        }
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        pv->counter = 0;
        pv->unk_1B0 = 2;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }

    if (moby->state == 0x25) {
        crate_debris_spawn_us(moby, 0xF, (u8 *)&ranger_debris_pieces_us, 0xFF, 0xB4, 0, 0, 0x23,
                          3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        ((s32 (*)(s32, s32, u8 *))moby_play_sound_mp)(2, 0, moby);
        /* BUG: this removes the moby again in every frame while it counts to the respawn, with
           its sound and debris each time. */
        moby_remove_us(moby);
        if (++pv->counter >= 0x1F5) {
            pv->counter = 0;
            moby->state = 0;
            pv->unk_1B4 = 0;
            pv->unk_1B0 = 1;
            fill_words_us(pv->unk_1A4, 0, 0x48);
        }
    }
    if (moby->state == 0x27) {
        pv->counter = 0;
        moby->state = 0;
        pv->unk_1B4 = 0;
        pv->unk_1B0 = 1;
        fill_words_us(pv->unk_1A4, 0, 0x48);
        {
        struct MsgRecord *msg = (struct MsgRecord *)net_msg_alloc();
        u8 *q;
        s32 off;

        if (msg == 0) {
            return;
        }
        off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(0, net_next_object_id_us(2), net_time_us[0] + 0x1F4, 0x19F6, msg);
        q = (u8 *)msg + off;
        *(s32 *)q = ((u8 *)moby - moby_array_base_us) >> 8;
        q += 4;
        msg->msg = q - (u8 *)msg;
        }
        pv->unk_1B0 = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update_us, ball_bot_spawner_net_think_us, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update_us, ball_bot_net_think_us, ball_bot_net_create);
        pv->counter = 0;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L40_003D86B8 */
