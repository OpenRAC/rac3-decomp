#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_core_records.h"
#include "structs/shared_audio_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_003F0970 */
#include "vu0.h"


extern s32 *D_L40_002412A0;
extern u8 scramble_table_us[];
extern RangerBotCheckPlayersNearView D_L40_003AA820[];
extern s32 net_client_index_us[];
extern struct MpHero *hero_local_get_us(s32);
extern f32 dist2_xy(void *, void *);
extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);
extern void tyhrranoid_one_eyed_death_callback(void);
extern void frame_draw_callback_add(void (*)(void), s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void unit_net_send_value_us(void *, void *, void *);
extern s32 squad_table_member_count(s32);
extern s32 squad_table_call_for_id(s32);
extern void squad_leader_set_followers_value(char *, int);

static __inline__ u32 decode_003F0E18(u8 *q) {
    ScrambledHeroValue buf;
    s32 n, k, m, j;
    u8 *d;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (j = 0; j < 40; j += 5) {
        *d++ = scramble_table_us[m + ((k + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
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
void ranger_bot_check_players_near_us(struct Moby *self, void *a1) {
    struct SquadVars *v = self->pvar;
    struct MpHero *p;
    s32 i;
    u8 flag;
    struct PickupRecord *r;

    if (v->unk_304 != 0) {
        return;
    }
    for (i = 0; i < *D_L40_002412A0; i++) {
        p = hero_local_get_us(i);
        if (v->unk_264 != 0x539) {
            continue;
        }
        if (p->net_data == 0) {
            continue;
        }
        if (p->vehicle_mode != 0) {
            continue;
        }
        if (squad_table_member_count(((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)p->net_data)->unk_04)->unk_38) != 0) {
            continue;
        }
        if (v->team != -1) {
            if (p == 0) {
                continue;
            }
            if (p->net_data == 0) {
                continue;
            }
            if (((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)p->net_data)->unk_04)->unk_40 != v->team) {
                continue;
            }
        }
        if (!(dist2_xy(&self->position, &p->body_moby->position) < 9.0f)) {
            continue;
        }
        if (!(fabs_asm(self->position.z - p->body_moby->position.z) < 5.0f)) {
            continue;
        }
        if ((decode_003F0E18(p->state_type) ^ 20) == 0) {
            continue;
        }
        r = p->own_camera;
        if ((flag = r != 0 ? (r->unk_27B != 0 && (decode_003F0E18(&p->state) ^ 0x31) == 0) : 0)) {
            continue;
        }
        if (mp_profile_flag_test_us(p, 0x15) == 0) {
            help_show_mp_us(p, 0x15);
        }
        if ((u32)(D_L40_003AA820[p->player_index].unk_00 - 4) < 2) {
            continue;
        }
        D_L40_003AA820[p->player_index].unk_00 = 6;
        D_L40_003AA820[p->player_index].unk_08 = 10;
        D_L40_003AA820[p->player_index].unk_04 = 0;
        frame_draw_callback_add(tyhrranoid_one_eyed_death_callback, (s32)p->body_moby);
        if ((((struct MenuReadButtonsRepeatRecord *)p->pad)->unk_1A4 & 0x10) == 0) {
            continue;
        }
        if (squad_table_call_for_id(((struct RangerBotCheckPlayersNearRecord *)((struct NetRecord *)p->net_data)->unk_04)->unk_38) == 0) {
            continue;
        }
        if (mp_profile_flag_test_us(p, 0x10) == 0) {
            help_show_mp_us(p, 0x10);
        }
        class_sound_play_mp(10, 0, self, 0x109D);
        v->unk_33E = 1;
        squad_leader_set_followers_value((char *)self, p->collector_uid);
        break;
    }
    if (v->unk_33E != 0) {
        unit_net_send_value_us(a1, (void *)net_client_index_us[0], self);
        v->unk_33E = 0;
    }
}
/* localdecomp:end func_L40_003F0970 */
