#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mp_node_handle_event.h"

/* localdecomp:start func_L39_0053DA40 */
typedef struct {
    u8 pad[136];
    s32 f88[1];
} NodeTeamTableView;
typedef struct { u32 w0; s32 w4; } MpNodeEvent;
typedef struct {
    u8 p0[0x1C]; s32 node_index; u8 p20[0x20]; s32 f40; u8 p44[0x24]; s32 f68; u8 p6C[0x40]; s32 turret_group; u8 pB0[8]; s32 rebuild_count; s32 turrets_down_frames;
} MpNodeEventVars;
extern NodeTeamTableView *team_code_table[];
extern s32 mp_node_event_1_team[];
extern void guber_event_read(MpNodeEvent *, void *, s32);
extern void node_turret_group_restore(s32, s32);

/* Applies one network event to a multiplayer node: event 0 sets the flag at pvar +0x40, event 1
   keeps the value of the earliest such event (probably the winning team), and event 2 rebuilds
   the node's turret group and counts the rebuild. */
void mp_node_handle_event(u8 *moby, MpNodeEvent *event) {
    MpNodeEventVars *pvars = *(MpNodeEventVars **)(moby + 0x68);
    s32 value;
    switch (event->w0 & 0xF) {
    case 0:
        pvars->f40 = 1;
        break;
    case 1:
        guber_event_read(event, &value, 4);
        if (pvars->f68 == -1 || event->w4 + (s32)(event->w0 >> 13) < pvars->f68) {
            mp_node_event_1_team[0] = value;
            pvars->f68 = event->w4 + (s32)(event->w0 >> 13);
        }
        break;
    case 2:
        node_turret_group_restore(pvars->turret_group, team_code_table[0]->f88[pvars->node_index]);
        pvars->turrets_down_frames = 0;
        pvars->rebuild_count++;
        break;
    }
}
/* localdecomp:end func_L39_0053DA40 */

/* localdecomp:start func_L39_0053DB28 */
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    u8 *f68;
} MpNodeSendMoby;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad44[0x68];
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
} MpNodeSendVars;
typedef struct {
    u8 pad0[0x180];
    s32 f180;
} MpMatchSettingsModeView;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x89];
    s16 fAA;
    u8 padAC[0x54];
} MpNodeCoreMoby;
extern MpMatchSettingsModeView *mp_match_settings_ptr;
extern MpNodeCoreMoby *mp_moby_instances;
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
s32 mp_node_send_events(MpNodeSendMoby *moby, s32 mode) {
    MpNodeSendVars *pvars;
    if (mode == 0 && moby->f20 == 2) {
        pvars = (MpNodeSendVars *)moby->f68;
        if (pvars->f40 == 0) {
            if (!moby_group_count(pvars->fB0, 5, 0)) {
                if (!moby_has_event_0((s32)moby)) {
                    moby_send_event_0((s32)moby);
                }
            }
        } else {
            if (mp_match_settings_ptr->f180 == 0 && pvars->fB4 >= 0) {
                MpNodeCoreMoby *core = (MpNodeCoreMoby *)((pvars->fB4 << 8) + (s32)mp_moby_instances);
                if (core->fAA == 0x1C57 && core->f20 == moby->f20) {
                    if (!moby_has_event_1((s32)moby)) mp_node_send_event_1((u8 *)moby);
                }
            }
            if (!moby_group_count(pvars->fAC, 7, 0)) {
                /* 30 s at 50 frames per second, plus 10 s for every earlier rebuild. */
                if (pvars->fBC >= (s32)((f32)(pvars->fB8 * 10 + 30) * 50.0f)) {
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
    f32 f4;
    f32 f8;
    u8 padC[0xC];
    s32 f18;
    s32 node_index;
    u8 pad20[4];
    s32 f24;
    u8 pad28[0x18];
    s32 f40;
    s32 f44[4][2];
    u8 pad64[4];
    s32 f68;
    u8 pad6C[8];
    s32 f74;
    s32 f78;
    u8 pad7C[0x14];
    s32 f90[6];
    u8 padA8[4];
    s32 turret_group;
    s32 structure_group;
    s32 core_index;
    s32 rebuild_count;
    s32 turrets_down_frames;
    s32 warning_timer;
    s32 critical_warning_armed;
    u8 padC8[0x54];
    s32 f11C;
    u8 pad120[0x30];
    s32 f150[4][2];
    s32 f170[6];
    s32 f188;
    s32 f18C;
    s32 f190;
} MpNodeVars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x34];
    MpNodeVars *f68;
} MpNodeMoby;

typedef struct {
    u8 pad0[0x40];
    s32 f40[8];
    u8 pad60[0x28];
    s32 f88[8];
    u8 padA8[0x60];
    f32 f108[8];
    f32 f128[8];
    f32 f148[8];
} MpNodeTable;

typedef struct {
    u8 pad[0x20C];
    MpNodeTable *f20C;
} MpScoreTable;

typedef struct {
    u8 pad0[0x180];
    s32 f180;
    u8 pad184[0xC];
    s8 f190;
    s8 f191;
    s8 pad192[2];
    s8 f194;
} MpNodeMatchSettings;

typedef struct {
    u8 pad0[4];
    s16 f4;
} NodeDamageRecord;

__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024BF5C, 16");
extern s32 *mp_local_player_count;
extern MpScoreTable mp_score_table;
extern s16 *moby_group_table[];
extern s32 moby_group_last_index;
extern u8 *mp_moby_instances_0053DC78;

extern void draw_callback2_add(void *, void *);
extern void moby_remove(void *);
extern s32 moby_make_guber(void *, s32, s32);
extern f32 rand_angle_mp(void);
extern NodeDamageRecord *moby_damage_record(void *);
extern void message_show(s32, s32, s32);
extern s32 timer_tick(void *);
extern u8 *hero_local_get(s32);
extern void mp_node_beam_draw();
extern s32 moby_group_count(s32, s32, s32);

/* Per-frame update of a multiplayer node: registers its draw callback, sets up its pvars, totals
   the maximum and current health of its structures, warns the owning team's local players when
   the health drops, and counts the frames all its turrets have been down. */
void mp_node_update(MpNodeMoby *moby) {
    MpNodeVars *pvars = moby->f68;
    s32 i;
    s32 j;
    s32 node_index;

    if (moby->f20 != 0) {
        draw_callback2_add(mp_node_beam_draw, moby);
    }
    if (moby->f20 == 0) {
        if (((MpNodeMatchSettings *)mp_match_settings_ptr)->f190 == 0) {
            moby_remove(moby);
            return;
        }
        moby_make_guber(moby, -1, 1);
        moby->f20 = 1;
        moby->f30 = 0xFF;
        moby->f32 = 0x1FF;
        pvars->f18 = 0;
        pvars->f4 = rand_angle_mp();
        pvars->f8 = rand_angle_mp();
        pvars->warning_timer = 500;
        pvars->critical_warning_armed = 1;
        pvars->rebuild_count = 0;
        node_index = 0;
        for (i = 0; i < 8; i++) {
            if ((u8 *)mp_moby_instances + (mp_score_table.f20C->f40[i] << 8) == (u8 *)moby) {
                node_index = i;
                break;
            }
        }
        mp_score_table.f20C->f108[node_index] = 100.0f;
        mp_score_table.f20C->f148[node_index] = 100.0f;
        mp_score_table.f20C->f128[node_index] = 100.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                pvars->f44[i][j] = 0;
                pvars->f150[i][j] = 0;
            }
        }
        for (i = 0; i < 6; i++) {
            pvars->f90[i] = 0;
            pvars->f170[i] = 0;
        }
        pvars->node_index = node_index;
        pvars->f68 = -1;
        pvars->f188 = 0;
        pvars->f11C = 0;
        pvars->f18C = 0;
        pvars->f74 = 0;
        pvars->f190 = 0;
        pvars->f78 = 0;
        pvars->f24 = 0;
    } else if (moby->f20 == 1) {
        s16 *member;
        NodeDamageRecord *damage_record;
        mp_score_table.f20C->f108[pvars->node_index] = 0;
        if (((MpNodeMatchSettings *)mp_match_settings_ptr)->f194 != 0) {
            for (member = moby_group_table[pvars->structure_group];
                 (pvars->structure_group & 0xFF) != 0xFF && pvars->structure_group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_group_table[pvars->structure_group]);
                 member++) {
                u8 *o = (u8 *)mp_moby_instances + ((u16)member[0] & 0x7FFF) * 256;
                if (o == 0) break;
                damage_record = moby_damage_record(o);
                if (damage_record != 0) {
                    mp_score_table.f20C->f108[pvars->node_index] += damage_record->f4;
                }
            }
        }
        if (pvars->core_index >= 0) {
            damage_record = moby_damage_record(mp_moby_instances_0053DC78 + (pvars->core_index << 8));
            if (damage_record != 0) {
                mp_score_table.f20C->f108[pvars->node_index] += damage_record->f4;
            }
        }
        mp_score_table.f20C->f148[pvars->node_index] = mp_score_table.f20C->f108[pvars->node_index];
        mp_score_table.f20C->f128[pvars->node_index] = mp_score_table.f20C->f108[pvars->node_index];
        moby->f20 = 2;
    } else if (moby->f20 == 2) {
        s16 *member;
        NodeDamageRecord *damage_record;
        f32 *health;
        u8 *warning_timer;
        s32 went_critical;
        mp_score_table.f20C->f148[pvars->node_index] = 0;
        warning_timer = (u8 *)&pvars->warning_timer;
        if (((MpNodeMatchSettings *)mp_match_settings_ptr)->f194 != 0) {
            for (member = moby_group_table[pvars->structure_group];
                 (pvars->structure_group & 0xFF) != 0xFF && pvars->structure_group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_group_table[pvars->structure_group]);
                 member++) {
                u8 *o = (u8 *)mp_moby_instances + ((u16)member[0] & 0x7FFF) * 256;
                if (o == 0) break;
                health = (f32 *)moby_damage_record(o);
                if (health != 0) {
                    mp_score_table.f20C->f148[pvars->node_index] += *health;
                }
            }
        }
        if (pvars->core_index >= 0) {
            health = (f32 *)moby_damage_record(mp_moby_instances_0053DC78 + (pvars->core_index << 8));
            if (health != 0) {
                mp_score_table.f20C->f148[pvars->node_index] += *health;
            }
        }
        timer_tick(warning_timer);
        if (((MpNodeMatchSettings *)mp_match_settings_ptr)->f180 == 0) {
            if (mp_score_table.f20C->f148[pvars->node_index] != mp_score_table.f20C->f128[pvars->node_index]) {
                went_critical = 0;
                if (pvars->critical_warning_armed == 1) {
                    /* Below 20% health the critical message is sent once, without waiting for
                       the timer. */
                    if (mp_score_table.f20C->f148[pvars->node_index] < mp_score_table.f20C->f108[pvars->node_index] * 0.2f) {
                        pvars->critical_warning_armed = 0;
                        went_critical = 1;
                    }
                }
                if ((pvars->critical_warning_armed != 0 && pvars->warning_timer == 0) || went_critical != 0) {
                    s32 team = mp_score_table.f20C->f88[pvars->node_index];
                    s32 k;
                    pvars->warning_timer = 0x8CA;
                    for (k = 0; k < *mp_local_player_count; k++) {
                        u8 *player = hero_local_get(k);
                        if (player != 0 && *(s32 *)(player + 0x2548) == team) {
                            if (went_critical != 0) {
                                message_show(0x1160, -1, player[0x24C9]);
                            } else {
                                message_show(0x115F, -1, player[0x24C9]);
                            }
                        }
                    }
                }
            }
        }
        if (pvars->f40 != 0) {
            if (moby_group_count(pvars->turret_group, 7, 0) == 0) {
                pvars->turrets_down_frames = pvars->turrets_down_frames + 1;
            } else {
                pvars->turrets_down_frames = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0053DC78 */
