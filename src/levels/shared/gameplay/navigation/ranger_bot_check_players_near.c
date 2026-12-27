#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/mp_core_records.h"
#include "structs/shared_audio_records.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L40_003F0E18 */
#include "vu0.h"


extern s32 *mp_local_player_count;
extern u8 scramble_table[];
extern RangerBotCheckPlayersNearView D_L40_003AA6E0[];
extern s32 net_client_index[];
extern struct MpHero *hero_local_get(s32);
extern f32 dist2_xy(void *, void *);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void tyhrranoid_one_eyed_death_callback(void);
extern void frame_draw_callback_add(void (*)(void), s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void unit_net_send_value(void *, void *, void *);
extern s32 squad_table_member_count(s32);
extern s32 squad_table_call_for_id(s32);
extern void squad_leader_set_followers_value(char *, int);


/* Decodes a value the game keeps scrambled in the player struct: the byte at q selects 8 bytes
   of the table `scramble_table`, which are XORed with the address to give the returned second
   word. Returns 0 when the byte is 0. */
static __inline__ u32 decode_003F0E18(u8 *scrambled) {
    ScrambledHeroValue buf;
    s32 key, shift, table_base, j;
    u8 *out;
    if (*scrambled == 0) {
        return 0;
    }
    key = *scrambled;
    shift = ((u32)scrambled - key) & 7;
    table_base = key + 1;
    out = buf.b;
    for (j = 0; j < 40; j += 5) {
        *out++ = scramble_table[table_base + ((shift + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)scrambled;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * For each local player (hero_local_get) of the unit's team that stands within 3 (xy) and 5 (z) of
 * the unit and is not at the decoded value 20, flags the player's entry in D_L40_003AA6E0 (value
 * 6), queues a draw callback, shows help messages 0x15 and 0x10, plays class sound 10 and marks
 * vars +0x33E; then sends unit_net_send_value.
 * @param moby the unit moby (class 0x109D)
 * @param uid the unit's UID.
 */
void ranger_bot_check_players_near(u8 *moby, void *uid) {
    struct SquadVars *pvars = *(u8 **)&((struct Moby *)moby)->pvar;
    struct MpHero *player;
    s32 player_index;
    u8 flag;
    struct PickupRecord *block;

    if (pvars->unk_304 != 0) {
        return;
    }
    for (player_index = 0; player_index < *mp_local_player_count; player_index++) {
        player = hero_local_get(player_index);
        if (pvars->unk_264 != 0x539) {
            continue;
        }
        if (player->net_data == 0) {
            continue;
        }
        if (player->vehicle_mode != 0) {
            continue;
        }
        if (squad_table_member_count(((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)player->net_data)->unk_04)->unk_38) != 0) {
            continue;
        }
        if (pvars->team != -1) {
            if (player == 0) {
                continue;
            }
            if (player->net_data == 0) {
                continue;
            }
            if (((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)player->net_data)->unk_04)->unk_40 != pvars->team) {
                continue;
            }
        }
        if (!(dist2_xy(moby + 0x10, &player->body_moby->position) < 9.0f)) {
            continue;
        }
        if (!(fabs_asm(((struct Moby *)moby)->position.z - player->body_moby->position.z) < 5.0f)) {
            continue;
        }
        if ((decode_003F0E18(player->state_type) ^ 20) == 0) {
            continue;
        }
        block = player->own_camera;
        if ((flag = block != 0 ? (block->unk_27B != 0 && (decode_003F0E18(&player->state) ^ 0x31) == 0) : 0)) {
            continue;
        }
        if (mp_profile_flag_test(player, 0x15) == 0) {
            help_show_mp(player, 0x15);
        }
        if ((u32)(D_L40_003AA6E0[player->player_index].unk_00 - 4) < 2) {
            continue;
        }
        D_L40_003AA6E0[player->player_index].unk_00 = 6;
        D_L40_003AA6E0[player->player_index].unk_08 = 10;
        D_L40_003AA6E0[player->player_index].unk_04 = 0;
        frame_draw_callback_add(tyhrranoid_one_eyed_death_callback, (s32)player->body_moby);
        if ((((struct MenuReadButtonsRepeatRecord *)player->pad)->unk_1A4 & 0x10) == 0) {
            continue;
        }
        if (squad_table_call_for_id(((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)player->net_data)->unk_04)->unk_38) == 0) {
            continue;
        }
        if (mp_profile_flag_test(player, 0x10) == 0) {
            help_show_mp(player, 0x10);
        }
        class_sound_play_mp(10, 0, moby, 0x109D);
        pvars->unk_33E = 1;
        squad_leader_set_followers_value(moby, player->collector_uid);
        break;
    }
    if (pvars->unk_33E != 0) {
        unit_net_send_value(uid, (void *)net_client_index[0], moby);
        pvars->unk_33E = 0;
    }
}
/* localdecomp:end func_L40_003F0E18 */
