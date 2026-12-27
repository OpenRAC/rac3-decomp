#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/ball_bot_spawner_moby_update.h"
#include "pvars/shared_moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/moby_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_003D88A8 */


extern struct MpMatchSettings *net_game_settings;
__asm__(".extern D_00241640, 16");
extern u8 *moby_array_003D88A8;
__asm__(".extern D_L40_0024845C_003D88A8, 4");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern s32 ranger_debris_pieces;
__asm__(".extern D_L40_00242930, 16");
extern s32 net_time[];
extern s32 D_001A5E00 __attribute__((section(".data")));

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern void autoaim_table_add(void *, s32);
extern s32 net_msg_header(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32, void *, void *, void *);
extern s32 moby_owned_by_console(s32);
extern void ball_bot_spawner_net_update(u8 *);
extern void ball_bot_spawner_net_think(u8 *);
extern void ball_bot_spawner_net_create(void);
extern void ball_bot_net_update(void);
extern void ball_bot_net_think(void);
extern void ball_bot_net_create(void);

/*
 * Moby update of the Ball Bot spawner (class 0x19F6). pVar +0x1B0 is the boot state: 0 new, 1
 * create message due, 2 running. The function registers the spawner and Ball Bot classes (0x19F6
 * and 0x109A) with net_class_register, sends the create message through the net message queue and
 * shows the destroyed state. State 0x25 is destroyed: debris and a sound, then a respawn counter
 * (pVar +0x1C0) that resets the spawner after 0x1A2 frames. State 0x26 is the shut-down state used
 * when the game is not online (`net_game_settings` +0x18D is 0).
 * @param moby the spawner moby.
 */
void ball_bot_spawner_moby_update(struct Moby *moby) {
    struct BallBotSpawnerMobyVars *pvar = moby->pvar;
    struct Moby *unit;

    if (pvar->unk_1A0 == -1 && moby->state == 0) {
        if (net_game_settings->options.droids == 0) {
            if (pvar->unit_index != -1) {
                moby_remove(moby_array_003D88A8 + (pvar->unit_index << 8));
            }
            moby_remove(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        moby->state = 0x26;
        pvar->unk_1B0 = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        if (pvar->unit_index != -1) {
            autoaim_table_add(moby_array_003D88A8 + (pvar->unit_index << 8), -1);
        }
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    if (pvar->unk_1B0 == 0) {
        if (net_game_settings->options.droids == 0) {
            if (pvar->unit_index != -1) {
                moby_remove(moby_array_003D88A8 + (pvar->unit_index << 8));
            }
            moby_remove(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        pvar->unk_1B0 = 1;
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->update_dist = 0xFF;
        moby_sounds_stop_mp(moby, 1);
        if (pvar->unit_index != -1) {
            autoaim_table_add(moby_array_003D88A8 + (pvar->unit_index << 8), -1);
            unit = (struct Moby *)moby_array;
            unit[pvar->unit_index].mode_flags |= 0x41;
            unit[pvar->unit_index].mode_flags &= 0xEFFF;
            unit[pvar->unit_index].collision = 0;
            moby_sounds_stop_mp((u8 *)unit + (pvar->unit_index << 8), 1);
        }
    } else if (moby_owned_by_console(((u8 *)moby - moby_array_003D88A8) >> 8) != 0) {
        if (pvar->unk_1B0 == 1) {
            if (pvar->unk_1D8 == 1 && D_001A5E00 >= 3) {
                moby_remove(moby);
                return;
            }
            {
            struct MsgRecord *msg = (struct MsgRecord *)net_msg_alloc();
            u8 *q;
            s32 off;

            if (msg == 0) {
                return;
            }
            off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x19F6, msg);
            q = (u8 *)msg + off;
            *(s32 *)q = ((u8 *)moby - moby_array) >> 8;
            q += 4;
            msg->msg = q - (u8 *)msg;
            }
            pvar->unk_1B0 = 2;
            net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
            net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
            pvar->counter = 0;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
        }
    } else if (pvar->unk_1B0 == 1) {
        if (pvar->unk_1D8 == 1 && D_001A5E00 >= 3) {
            moby_remove(moby);
            return;
        }
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        pvar->counter = 0;
        pvar->unk_1B0 = 2;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }

    if (moby->state == 0x25) {
        crate_debris_spawn(moby, 0xF, (u8 *)&ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23,
                          3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        ((s32 (*)(s32, s32, u8 *))moby_play_sound_mp)(2, 0, moby);
        /* BUG: this removes the moby again in every frame while it counts to the respawn, with
           its sound and debris each time. */
        moby_remove(moby);
        if (++pvar->counter >= 0x1A2) {
            pvar->counter = 0;
            moby->state = 0;
            pvar->unk_1B4 = 0;
            pvar->unk_1B0 = 1;
            fill_words(pvar->unk_1A4, 0, 0x48);
        }
    }
    if (moby->state == 0x27) {
        pvar->counter = 0;
        moby->state = 0;
        pvar->unk_1B4 = 0;
        pvar->unk_1B0 = 1;
        fill_words(pvar->unk_1A4, 0, 0x48);
        {
        struct MsgRecord *msg = (struct MsgRecord *)net_msg_alloc();
        u8 *q;
        s32 off;

        if (msg == 0) {
            return;
        }
        off = ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(0, net_next_object_id(2), net_time[0] + 0x1F4, 0x19F6, msg);
        q = (u8 *)msg + off;
        *(s32 *)q = ((u8 *)moby - moby_array) >> 8;
        q += 4;
        msg->msg = q - (u8 *)msg;
        }
        pvar->unk_1B0 = 2;
        net_class_register(0x19F6, ball_bot_spawner_net_update, ball_bot_spawner_net_think, ball_bot_spawner_net_create);
        net_class_register(0x109A, ball_bot_net_update, ball_bot_net_think, ball_bot_net_create);
        pvar->counter = 0;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L40_003D88A8 */
