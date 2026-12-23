#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/droid_spawner_update.h"

/* localdecomp:start func_L40_00420BC8 */
typedef struct { u8 pad[0x128]; s32 w128; u8 pad12C[0x168 - 0x12C]; u8 b168; } MpNetworkHostView;

extern MpNetworkHostView mp_network_state;
__asm__(".extern D_L40_00241640_00420BC8, 16");
extern s8 *mp_match_settings_l40;
__asm__(".extern D_L40_0024845C, 16");
extern u8 *moby_array;
extern s16 *moby_group_table[];
extern s32 moby_group_last_index;
extern void moby_remove(u8 *a0);
extern void func_L39_0061C1E0(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 net_class_register(s32, s32, s32, s32);
extern void droid_spawner_net_update();
extern void droid_spawner_net_think();
extern u8 *droid_spawner_net_create(s32, s32, u8 *);
extern void shock_droid_net_update();
extern void shock_droid_net_think();
extern u8 *shock_droid_net_create();
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 *net_msg_alloc(void);
extern s32 net_next_object_id(s32);
extern s32 net_msg_header(s32, s32, s32, s32, u8 *);
extern void fill_words(void *, s32, s32);

/* droid_spawner_update: update of the Shock Droid spawner moby: when its network state (pVar +0x2A0) is 0 it removes itself if the match setting `mp_match_settings_l40` +0x18D is off, otherwise it makes its guber, registers the spawner and droid classes
 * (net_class_register 0x1A91 and 0x1A1B), puts the mobys it links (the table `moby_group_table`) into the autoaim table, and, on the host, sends its create message. State 0x25 waits 0x1A2 frames then
 * resets the spawner; state 0x27 re-sends the create message at once.
 * @param moby the spawner */
void droid_spawner_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s16 *group_entry;
    u8 *linked_moby;
    u8 *msg;
    u8 *write_ptr;
    s32 st;

    if (*(s32 *)(pvar + 0x290) == -1 && moby[0x20] == 0) {
        if (mp_match_settings_l40[0x18D] == 0) {
            moby_remove(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        moby[0x20] = 0x26;
        *(s32 *)(pvar + 0x2A0) = 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        *(s32 *)(pvar + 0x2AC) = -1;
        group_entry = moby_group_table[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= moby_group_last_index && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == moby_group_table[*(s32 *)(pvar + 0x464)])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            func_L39_0061C1E0(linked_moby, -1);
            group_entry++;
        }
        return;
    }
    if (*(s32 *)(pvar + 0x2A0) == 0) {
        if (mp_match_settings_l40[0x18D] == 0) {
            moby_remove(moby);
            return;
        }
        *(s32 *)(pvar + 0x2AC) = -1;
        func_L39_0061C1E0(moby, -1);
        *(s32 *)(pvar + 0x2A0) = 1;
        moby[0x30] = 0xFF;
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + 0.6f;
        group_entry = moby_group_table[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= moby_group_last_index && group_entry != 0
               && (group_entry[-1] >= 0 || group_entry == moby_group_table[*(s32 *)(pvar + 0x464)])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            func_L39_0061C1E0(linked_moby, -1);
            group_entry++;
        }
    } else if (mp_network_state.b168 != 0) {
        if (*(s32 *)(pvar + 0x2A0) == 1) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            write_ptr = msg + net_msg_header(0, net_next_object_id(2), mp_network_state.w128 + 500, 0x1A91, msg);
            *(s32 *)write_ptr = (moby - moby_array) >> 8;
            write_ptr += 4;
            *(s32 *)msg = write_ptr - msg;
            *(s32 *)(pvar + 0x2A0) = 2;
            net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
            net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
            *(s32 *)(pvar + 0x2B0) = 0;
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    } else if (*(s32 *)(pvar + 0x2A0) == 1) {
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        *(s32 *)(pvar + 0x2B0) = 0;
        *(s32 *)(pvar + 0x2A0) = 2;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
    if (moby[0x20] == 0x25) {
        moby_remove(moby);
        if (++*(s32 *)(pvar + 0x2B0) >= 0x1A2) {
            *(s32 *)(pvar + 0x2B0) = 0;
            moby[0x20] = 0;
            *(s32 *)(pvar + 0x2A4) = 0;
            *(s32 *)(pvar + 0x2A0) = 1;
            fill_words(pvar + 0x294, 0, 0x1D8);
        }
    }
    if (moby[0x20] == 0x27) {
        *(s32 *)(pvar + 0x2B0) = 0;
        moby[0x20] = 0;
        *(s32 *)(pvar + 0x2A4) = 0;
        *(s32 *)(pvar + 0x2A0) = 1;
        fill_words(pvar + 0x294, 0, 0x1D8);
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        write_ptr = msg + net_msg_header(0, net_next_object_id(2), mp_network_state.w128 + 500, 0x1A91, msg);
        *(s32 *)write_ptr = (moby - moby_array) >> 8;
        write_ptr += 4;
        *(s32 *)msg = write_ptr - msg;
        *(s32 *)(pvar + 0x2A0) = 2;
        net_class_register(0x1A91, (s32)droid_spawner_net_update, (s32)droid_spawner_net_think, (s32)droid_spawner_net_create);
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        *(s32 *)(pvar + 0x2B0) = 0;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_00420BC8 */

/* localdecomp:start func_L40_00421148 */
typedef struct { u8 pad[0x30]; u8 x30; u8 x31; u16 x32; u16 x34; } DroidSpawnerMobyFlags;
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *, s32, s32);
extern void moby_update_bounds(u8 *m);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 *mp_local_player_count;

/* droid_spawner_net_create: the Shock Droid spawner class's (0x1A91) network create callback: attaches the moby, clears its state from +0x294 (0x1D8 bytes, keeping the target, team and path words) and sets walker limits, health 1.3 and a spawn count of at least 100.
 * @return the moby, or 0 */
u8 *droid_spawner_net_create(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 index = *(s32 *)(create_msg + 0x18);
    u8 *moby;
    u8 *pvar;
    s32 *uid_words = (s32 *)(create_msg + 8);
    s32 spawn_count;
    f32 max_health;
    s32 w2c0;
    f32 f2b8;
    s32 group_index;
    s32 w468;
    s32 path_index;

    moby = moby_guber_attach(0x1A91, uid_words[1], *(s32 *)(create_msg + 4), net_msg_from_console(create_msg), index);
    if (moby != 0) {
        ((DroidSpawnerMobyFlags *)moby)->x30 = 0x7F;
        ((DroidSpawnerMobyFlags *)moby)->x34 |= 0x20;
        ((DroidSpawnerMobyFlags *)moby)->x32 = 0x7F;
        pvar = *(u8 **)(moby + 0x68);
        if (*mp_local_player_count >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        *(s32 *)(pvar + 0x2B0) = 0;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvar + 0x2A4) = 0;
        spawn_count = *(s32 *)(pvar + 0x44C);
        if (spawn_count < 100) {
            spawn_count = 100;
        }
        max_health = *(f32 *)(pvar + 0x2B4);
        w2c0 = *(s32 *)(pvar + 0x2C0);
        f2b8 = *(f32 *)(pvar + 0x2B8);
        group_index = *(s32 *)(pvar + 0x464);
        w468 = *(s32 *)(pvar + 0x468);
        path_index = *(s32 *)(pvar + 0x454);
        fill_words(pvar + 0x294, 0, 0x1D8);
        *(f32 *)(pvar + 0x2B4) = max_health;
        *(s32 *)(pvar + 0x2C0) = w2c0;
        *(f32 *)(pvar + 0x2B8) = f2b8;
        *(s32 *)(pvar + 0x468) = w468;
        *(s32 *)(pvar + 0x464) = group_index;
        *(s32 *)(pvar + 0x454) = path_index;
        *(s32 *)(pvar + 0x2A0) = 2;
        moby_update_bounds(moby);
        walker_set_params(moby, 0.0012f, 0.060000002f, 0.0025132743f, 0.12566371f);
        *(f32 *)(pvar + 0x1B0) = 1.3f;
        *(f32 *)(pvar + 0x1AC) = 2.5f;
        *(f32 *)(pvar + 0x1A8) = 1.0f;
        *(s32 *)(pvar + 0x44C) = spawn_count;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x2B4);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x2B4);
    }
    return moby;
}
/* localdecomp:end func_L40_00421148 */
