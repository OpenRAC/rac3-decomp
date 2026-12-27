#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/droid_spawner_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00420BC8 */

extern struct MpNetworkState mp_network_state;
__asm__(".extern D_L40_00241640_00420BC8, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
__asm__(".extern D_L40_0024845C, 16");
extern u8 *moby_array;
extern s16 *moby_group_table[];
extern s32 moby_group_last_index;
extern void moby_remove(u8 *a0);
extern void autoaim_table_add(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 net_class_register(s32, s32, s32, s32);
extern void droid_spawner_net_update();
extern void droid_spawner_net_think();
extern struct Moby *droid_spawner_net_create(s32, s32, struct MsgRecord3 *);
extern void shock_droid_net_update();
extern void shock_droid_net_think();
extern u8 *shock_droid_net_create();
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_msg_header(s32, s32, s32, s32, struct MsgRecord *);
extern void fill_words(void *, s32, s32);

/*
 * Update of the Shock Droid spawner moby: when its network state (pVar +0x2A0) is 0 it removes
 * itself if the match setting `mp_match_settings_l40` +0x18D is off, otherwise it makes its guber,
 * registers the spawner and droid classes (net_class_register 0x1A91 and 0x1A1B), puts the mobys
 * it links (the table `moby_group_table`) into the autoaim table, and, on the host, sends its
 * create message. State 0x25 waits 0x1A2 frames then resets the spawner; state 0x27 re-sends the
 * create message at once.
 * @param moby the spawner.
 */
void droid_spawner_update(struct Moby *moby) {
    struct DroidSpawnerVars *pvar = moby->pvar;
    s16 *group_entry;
    u8 *linked_moby;
    struct MsgRecord *msg;
    u8 *write_ptr;
    s32 st;

    if (pvar->unk_290 == -1 && moby->state == 0) {
        if (mp_match_settings_l40->options.droids == 0) {
            moby_remove(moby);
            return;
        }
        autoaim_table_add(moby, -1);
        moby->state = 0x26;
        pvar->unk_2A0 = 2;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        pvar->unk_2AC = -1;
        group_entry = moby_group_table[pvar->moby_group_index];
        while ((pvar->moby_group_index & 0xFF) != 0xFF && pvar->moby_group_index <= moby_group_last_index && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == moby_group_table[pvar->moby_group_index])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            autoaim_table_add(linked_moby, -1);
            group_entry++;
        }
        return;
    }
    if (pvar->unk_2A0 == 0) {
        if (mp_match_settings_l40->options.droids == 0) {
            moby_remove(moby);
            return;
        }
        pvar->unk_2AC = -1;
        autoaim_table_add(moby, -1);
        pvar->unk_2A0 = 1;
        moby->update_dist = 0xFF;
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f) + 0.6f;
        group_entry = moby_group_table[pvar->moby_group_index];
        while ((pvar->moby_group_index & 0xFF) != 0xFF && pvar->moby_group_index <= moby_group_last_index && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == moby_group_table[pvar->moby_group_index])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            autoaim_table_add(linked_moby, -1);
            group_entry++;
        }
    } else if (mp_network_state.host != 0) {
        if (pvar->unk_2A0 == 1) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            write_ptr = (u8 *)msg + net_msg_header(0, net_next_object_id(2), mp_network_state.time + 500, 0x1A91, msg);
            *(s32 *)write_ptr = ((u8 *)moby - moby_array) >> 8;
            write_ptr += 4;
            msg->msg = write_ptr - (u8 *)msg;
            pvar->unk_2A0 = 2;
            net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
            net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
            pvar->unk_2B0 = 0;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
        }
    } else if (pvar->unk_2A0 == 1) {
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        pvar->unk_2B0 = 0;
        pvar->unk_2A0 = 2;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }
    if (moby->state == 0x25) {
        /* BUG: this removes the moby again in every frame while it counts to the respawn. */
        moby_remove(moby);
        if (++pvar->unk_2B0 >= 0x1A2) {
            pvar->unk_2B0 = 0;
            moby->state = 0;
            pvar->unk_2A4 = 0;
            pvar->unk_2A0 = 1;
            fill_words(pvar->unk_294, 0, 0x1D8);
        }
    }
    if (moby->state == 0x27) {
        pvar->unk_2B0 = 0;
        moby->state = 0;
        pvar->unk_2A4 = 0;
        pvar->unk_2A0 = 1;
        fill_words(pvar->unk_294, 0, 0x1D8);
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        write_ptr = (u8 *)msg + net_msg_header(0, net_next_object_id(2), mp_network_state.time + 500, 0x1A91, msg);
        *(s32 *)write_ptr = ((u8 *)moby - moby_array) >> 8;
        write_ptr += 4;
        msg->msg = write_ptr - (u8 *)msg;
        pvar->unk_2A0 = 2;
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        pvar->unk_2B0 = 0;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L40_00420BC8 */

/* localdecomp:start func_L40_00421148 */
extern s32 net_msg_from_console(struct MsgRecord3 *msg);
extern struct Moby *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void moby_update_bounds(struct Moby *m);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 *mp_local_player_count;

/*
 * The Shock Droid spawner class's (0x1A91) network create callback: attaches the moby, clears its
 * state from +0x294 (0x1D8 bytes, keeping the target, team and path words) and sets walker limits,
 * health 1.3 and a spawn count of at least 100.
 * @return the moby, or 0.
 */
struct Moby *droid_spawner_net_create(s32 unused0, s32 unused1, struct MsgRecord3 *create_msg) {
    s32 index = create_msg->unk_18;
    struct Moby *moby;
    struct DroidSpawnerNetCreateVars *pvar;
    s32 *uid_words = (s32 *)create_msg->unk_08;
    s32 spawn_count;
    f32 max_health;
    s32 w2c0;
    f32 f2b8;
    s32 group_index;
    s32 w468;
    s32 path_index;

    moby = moby_guber_attach(0x1A91, uid_words[1], create_msg->unk_04, net_msg_from_console(create_msg), index);
    if (moby != 0) {
        moby->update_dist = 0x7F;
        moby->mode_flags |= 0x20;
        moby->draw_dist = 0x7F;
        pvar = moby->pvar;
        if (*mp_local_player_count >= 2) {
            moby->lod_dist = 1;
        }
        pvar->unk_2B0 = 0;
        moby->state = 0;
        pvar->unk_2A4 = 0;
        spawn_count = pvar->spawn_count;
        if (spawn_count < 100) {
            spawn_count = 100;
        }
        max_health = pvar->max_health;
        w2c0 = pvar->unk_2C0;
        f2b8 = pvar->unk_2B8;
        group_index = pvar->group_index;
        w468 = pvar->unk_468;
        path_index = pvar->path_index;
        fill_words(pvar->unk_294, 0, 0x1D8);
        pvar->max_health = max_health;
        pvar->unk_2C0 = w2c0;
        pvar->unk_2B8 = f2b8;
        pvar->unk_468 = w468;
        pvar->group_index = group_index;
        pvar->path_index = path_index;
        pvar->unk_2A0 = 2;
        moby_update_bounds(moby);
        walker_set_params(moby, 0.0012f, 0.060000002f, 0.0025132743f, 0.12566371f);
        pvar->unk_1B0 = 1.3f;
        pvar->unk_1AC = 2.5f;
        pvar->unk_1A8 = 1.0f;
        pvar->spawn_count = spawn_count;
        pvar->max_health2 = pvar->max_health;
        pvar->max_health22 = pvar->max_health;
    }
    return moby;
}
/* localdecomp:end func_L40_00421148 */
