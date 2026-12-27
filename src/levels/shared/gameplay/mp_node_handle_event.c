#include "common.h"
#include "structs/enemy.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mp_node_handle_event.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0053DA40 */
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
} MpNodeEvent;
extern struct TeamCodeTable *team_code_table[];
extern s32 mp_node_event_1_team[];
extern void guber_event_read(MpNodeEvent *, void *, s32);
extern void node_turret_group_restore(s32, s32);

/* Applies one network event to a multiplayer node: event 0 sets the flag at pvar +0x40, event 1
   keeps the value of the earliest such event (probably the winning team), and event 2 rebuilds
   the node's turret group and counts the rebuild. */
void mp_node_handle_event(struct Moby *moby, MpNodeEvent *event) {
    struct MpNodeHandleEventVars *pvars = moby->pvar;
    s32 value;
    switch (event->unk_00 & 0xF) {
    case 0:
        pvars->unk_40 = 1;
        break;
    case 1:
        guber_event_read(event, &value, 4);
        if (pvars->unk_68 == -1 || event->unk_04 + (s32)(event->unk_00 >> 13) < pvars->unk_68) {
            mp_node_event_1_team[0] = value;
            pvars->unk_68 = event->unk_04 + (s32)(event->unk_00 >> 13);
        }
        break;
    case 2:
        node_turret_group_restore(pvars->turret_group, team_code_table[0]->tbl[pvars->node_index]);
        pvars->turrets_down_frames = 0;
        pvars->rebuild_count++;
        break;
    }
}
/* localdecomp:end func_L39_0053DA40 */

/* localdecomp:start func_L39_0053DB28 */
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct Moby *mp_moby_instances;
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_has_event_0(s32);
extern void moby_send_event_0(s32);
extern s32 moby_has_event_1(s32);
extern void mp_node_send_event_1(u8 *);
extern s32 moby_has_event_2(s32);
extern void moby_send_event_2(s32);

/* Sends the node's network events when their conditions are met and the event is not already
   queued: 0 once every member of its first group is in state 5, then 1 when the core moby
   reaches the node's state (game mode 0 only), and 2 after the turrets have stayed down long
   enough. Always returns 0. */
s32 mp_node_send_events(struct Moby *moby, s32 mode) {
    MpNodeSendVars *pvars;
    if (mode == 0 && moby->state == 2) {
        pvars = moby->pvar;
        if (pvars->unk_40 == 0) {
            if (!moby_group_count(pvars->group2, 5, 0)) {
                if (!moby_has_event_0((s32)moby)) {
                    moby_send_event_0((s32)moby);
                }
            }
        } else {
            if (mp_match_settings_ptr->mode == 0 && pvars->unk_B4 >= 0) {
                struct Moby *core = (struct Moby *)((pvars->unk_B4 << 8) + (s32)mp_moby_instances);
                if (core->oclass == 0x1C57 && core->state == moby->state) {
                    if (!moby_has_event_1((s32)moby)) mp_node_send_event_1((u8 *)moby);
                }
            }
            if (!moby_group_count(pvars->group, 7, 0)) {
                /* 30 s at 50 frames per second, plus 10 s for every earlier rebuild. */
                if (pvars->unk_BC >= (s32)((f32)(pvars->unk_B8 * 10 + 30) * 50.0f)) {
                    if (!moby_has_event_2((s32)moby)) {
                        moby_send_event_2((s32)moby);
                    }
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0053DB28 */

/* localdecomp:start func_L39_0053DC78 */
typedef struct {
    u8 pad0[4];
    f32 angle;
    f32 angle2;
    u8 padC[0xC];
    s32 unk_18;
    s32 node_index;
    u8 pad20[4];
    s32 unk_24;
    u8 pad28[0x18];
    s32 unk_40;
    s32 unk_44[4][2];
    u8 pad64[4];
    s32 unk_68;
    u8 pad6C[8];
    s32 unk_74;
    s32 unk_78;
    u8 pad7C[0x14];
    s32 unk_90[6];
    u8 padA8[4];
    s32 turret_group;
    s32 structure_group;
    s32 core_index;
    s32 rebuild_count;
    s32 turrets_down_frames;
    s32 warning_timer;
    s32 critical_warning_armed;
    u8 padC8[0x54];
    s32 unk_11C;
    u8 pad120[0x30];
    s32 unk_150[4][2];
    s32 unk_170[6];
    s32 unk_188;
    s32 unk_18C;
    s32 unk_190;
} MpNodeVars;




__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024BF5C, 16");
extern s32 *mp_local_player_count;
extern struct MpScoreTable mp_score_table;
extern s16 *moby_group_table[];
extern s32 moby_group_last_index;
extern u8 *mp_moby_instances_0053DC78;

extern void draw_callback2_add(void *, void *);
extern void moby_remove(void *);
extern s32 moby_make_guber(void *, s32, s32);
extern f32 rand_angle_mp(void);
extern struct DamageRecord *moby_damage_record(void *);
extern void message_show(s32, s32, s32);
extern s32 timer_tick(void *);
extern struct MpHero *hero_local_get(s32);
extern void mp_node_beam_draw();

/* Per-frame update of a multiplayer node: registers its draw callback, sets up its pvars, totals
   the maximum and current health of its structures, warns the owning team's local players when
   the health drops, and counts the frames all its turrets have been down. */
void mp_node_update(struct Moby *moby) {
    MpNodeVars *pvars = moby->pvar;
    s32 i;
    s32 j;
    s32 node_index;

    if (moby->state != 0) {
        draw_callback2_add(mp_node_beam_draw, moby);
    }
    if (moby->state == 0) {
        if (((struct MpMatchSettings *)mp_match_settings_ptr)->options.base_structures == 0) {
            moby_remove(moby);
            return;
        }
        moby_make_guber(moby, -1, 1);
        moby->state = 1;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        pvars->unk_18 = 0;
        pvars->angle = rand_angle_mp();
        pvars->angle2 = rand_angle_mp();
        pvars->warning_timer = 500;
        pvars->critical_warning_armed = 1;
        pvars->rebuild_count = 0;
        node_index = 0;
        for (i = 0; i < 8; i++) {
            if ((u8 *)mp_moby_instances + (mp_score_table.tbl->unk_40[i] << 8) == (u8 *)moby) {
                node_index = i;
                break;
            }
        }
        mp_score_table.tbl->unk_108[node_index] = 100.0f;
        mp_score_table.tbl->unk_148[node_index] = 100.0f;
        mp_score_table.tbl->unk_128[node_index] = 100.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                pvars->unk_44[i][j] = 0;
                pvars->unk_150[i][j] = 0;
            }
        }
        for (i = 0; i < 6; i++) {
            pvars->unk_90[i] = 0;
            pvars->unk_170[i] = 0;
        }
        pvars->node_index = node_index;
        pvars->unk_68 = -1;
        pvars->unk_188 = 0;
        pvars->unk_11C = 0;
        pvars->unk_18C = 0;
        pvars->unk_74 = 0;
        pvars->unk_190 = 0;
        pvars->unk_78 = 0;
        pvars->unk_24 = 0;
    } else if (moby->state == 1) {
        s16 *member;
        struct DamageRecord *damage_record;
        mp_score_table.tbl->unk_108[pvars->node_index] = 0;
        if (((struct MpMatchSettings *)mp_match_settings_ptr)->options.base_defenses != 0) {
            for (member = moby_group_table[pvars->structure_group];
                 (pvars->structure_group & 0xFF) != 0xFF && pvars->structure_group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_group_table[pvars->structure_group]);
                 member++) {
                u8 *o = (u8 *)mp_moby_instances + (member[0] & 0x7FFF) * 256;
                if (o == 0) break;
                damage_record = moby_damage_record(o);
                if (damage_record != 0) {
                    mp_score_table.tbl->unk_108[pvars->node_index] += damage_record->max_health;
                }
            }
        }
        if (pvars->core_index >= 0) {
            damage_record = moby_damage_record(mp_moby_instances_0053DC78 + (pvars->core_index << 8));
            if (damage_record != 0) {
                mp_score_table.tbl->unk_108[pvars->node_index] += damage_record->max_health;
            }
        }
        mp_score_table.tbl->unk_148[pvars->node_index] = mp_score_table.tbl->unk_108[pvars->node_index];
        mp_score_table.tbl->unk_128[pvars->node_index] = mp_score_table.tbl->unk_108[pvars->node_index];
        moby->state = 2;
    } else if (moby->state == 2) {
        s16 *member;
        struct DamageRecord *damage_record;
        struct DamageRecord *health;
        u8 *warning_timer;
        s32 went_critical;
        mp_score_table.tbl->unk_148[pvars->node_index] = 0;
        warning_timer = (u8 *)&pvars->warning_timer;
        if (((struct MpMatchSettings *)mp_match_settings_ptr)->options.base_defenses != 0) {
            for (member = moby_group_table[pvars->structure_group];
                 (pvars->structure_group & 0xFF) != 0xFF && pvars->structure_group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_group_table[pvars->structure_group]);
                 member++) {
                u8 *o = (u8 *)mp_moby_instances + (member[0] & 0x7FFF) * 256;
                if (o == 0) break;
                health = moby_damage_record(o);
                if (health != 0) {
                    mp_score_table.tbl->unk_148[pvars->node_index] += health->health;
                }
            }
        }
        if (pvars->core_index >= 0) {
            health = moby_damage_record(mp_moby_instances_0053DC78 + (pvars->core_index << 8));
            if (health != 0) {
                mp_score_table.tbl->unk_148[pvars->node_index] += health->health;
            }
        }
        timer_tick(warning_timer);
        if (((struct MpMatchSettings *)mp_match_settings_ptr)->mode == 0) {
            if (mp_score_table.tbl->unk_148[pvars->node_index] != mp_score_table.tbl->unk_128[pvars->node_index]) {
                went_critical = 0;
                if (pvars->critical_warning_armed == 1) {
                    /* Below 20% health the critical message is sent once, without waiting for
                       the timer. */
                    if (mp_score_table.tbl->unk_148[pvars->node_index] < mp_score_table.tbl->unk_108[pvars->node_index] * 0.2f) {
                        pvars->critical_warning_armed = 0;
                        went_critical = 1;
                    }
                }
                if ((pvars->critical_warning_armed != 0 && pvars->warning_timer == 0) || went_critical != 0) {
                    s32 team = mp_score_table.tbl->arr[pvars->node_index];
                    s32 k;
                    pvars->warning_timer = 0x8CA;
                    for (k = 0; k < *mp_local_player_count; k++) {
                        struct MpHero *player = hero_local_get(k);
                        if (player != 0 && player->team == team) {
                            if (went_critical != 0) {
                                message_show(0x1160, -1, player->local_player);
                            } else {
                                message_show(0x115F, -1, player->local_player);
                            }
                        }
                    }
                }
            }
        }
        if (pvars->unk_40 != 0) {
            if (moby_group_count(pvars->turret_group, 7, 0) == 0) {
                pvars->turrets_down_frames = pvars->turrets_down_frames + 1;
            } else {
                pvars->turrets_down_frames = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0053DC78 */
